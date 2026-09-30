/*
 * Shows, hides and refreshes the 60th HUD. Called 5 times a second by the loop in fn_hudInit.
 * Only shows while wearing a helmet with solar_60th_hud = 1 (solar_60th_fnc_hudCanUse).
 * Lays out the panels, fills in the squad list, weapon panel and camera feed, runs the helmet cam, and hands the
 * compass and radar what they need to draw every frame (solar_60th_hud_frame, drawn by solar_60th_fnc_hudFrame).
 *
 * Radar:   SQUAD // <callsign> ... <n> DOWN
 *          Heading-up scope, squad members as arrows in their fireteam colour pointing where they face,
 *          and a squad list beside it: name, SL / MED tags, distance, DOWN
 * Weapon:  <slot> ........ [ <fire mode> ]
 *          <weapon>
 *          <ammo> / <capacity> .... <n> MAGS, with an ammo bar
 *          ZERO <m>  //  <grenade> x<n>
 * Camera:  CAM // <name> ..... <distance>, then their helmet cam feed, or why there isn't one. Bottom right corner
 */
private _unit = call CBA_fnc_currentUnit;
private _layer = "solar_60th_hud";
private _display = uiNamespace getVariable ["solar_60th_hud_display", displayNull];
private _dialogOpen = !isNull (uiNamespace getVariable ["solar_60th_hud_camDialog", displayNull]);

private _show = solar_60th_hud_enabled
    && {!solar_60th_hud_hidden}
    && {[_unit] call solar_60th_fnc_hudCanUse}
    && {alive _unit}
    && {!(_unit getVariable ["ACE_isUnconscious", false])}
    && {isNull curatorCamera}
    && {!visibleMap}
    && {!_dialogOpen};

[_show] call solar_60th_fnc_hudHideOthers;

// Helmet cam: runs while the feed is on the HUD or the Squad Cameras menu is open
private _camTarget = missionNamespace getVariable ["solar_60th_hud_camTarget", objNull];
private _watch = [objNull, _camTarget] select (_dialogOpen || _show);
solar_60th_hud_camStatus = [_watch, solar_60th_hud_camViewMode] call solar_60th_fnc_hudCamera;

if (!_show) exitWith {
    solar_60th_hud_frame = createHashMap;
    if (!isNull _display) then {
        _layer cutText ["", "PLAIN"];
        uiNamespace setVariable ["solar_60th_hud_display", displayNull];
    };
};

if (isNull _display) then {
    _layer cutRsc ["solar_60th_RscHud", "PLAIN", -1, false];
    _display = uiNamespace getVariable ["solar_60th_hud_display", displayNull];
};
if (isNull _display) exitWith {};

private _controls = _display getVariable ["solar_60th_hud_controls", createHashMap];
if (count _controls == 0) then {
    _controls = [_display] call solar_60th_fnc_hudCreate;
};

// Colours
private _fnc_hex = {(_this select [0, 3]) call BIS_fnc_colorRGBtoHTML};
private _fnc_rgba = {params ["_color", "_alpha"]; (_color select [0, 3]) + [_alpha]};
private _accent = solar_60th_hud_colorAccent;
private _headerHex = solar_60th_hud_colorHeader call _fnc_hex;
private _textHex = solar_60th_hud_colorText call _fnc_hex;
private _warningHex = solar_60th_hud_colorWarning call _fnc_hex;
private _teamColors = createHashMapFromArray [
    ["MAIN", solar_60th_hud_colorText select [0, 3]],
    ["RED", [0.9, 0.3, 0.3]],
    ["GREEN", [0.35, 0.8, 0.35]],
    ["BLUE", [0.35, 0.6, 0.95]],
    ["YELLOW", [0.95, 0.85, 0.3]]
];

private _fnc_escape = {
    ((_this regexReplace ["&", "&amp;"]) regexReplace ["<", "&lt;"]) regexReplace [">", "&gt;"]
};
private _fnc_setText = {
    params ["_ctrl", "_text", "_left", "_top", "_width"];
    _ctrl ctrlSetStructuredText parseText _text;
    _ctrl ctrlSetPosition [_left, _top, _width, 1];
    _ctrl ctrlCommit 0;
    private _height = ctrlTextHeight _ctrl;
    _ctrl ctrlSetPosition [_left, _top, _width, _height];
    _ctrl ctrlCommit 0;
    _ctrl ctrlShow true;
    _height
};
private _fnc_setBox = {
    params ["_ctrl", "_color", "_position"];
    _ctrl ctrlSetBackgroundColor _color;
    _ctrl ctrlSetPosition _position;
    _ctrl ctrlCommit 0;
    _ctrl ctrlShow true;
};
// Hides every control of a part, by key prefix ("radar", "weapon", "cam")
private _fnc_hide = {
    params ["_prefix"];
    {
        private _ctrl = _controls get _x;
        if (_ctrl isEqualType controlNull) then {_ctrl ctrlShow false} else {{_x ctrlShow false} forEach _ctrl};
    } forEach ((keys _controls) select {(_x find _prefix) == 0});
};

private _s = solar_60th_hud_scale;
private _aspect = pixelH / pixelW; // x units to y units for the same number of pixels
private _pad = 0.006 * _s;
private _gap = 0.004 * _s;
private _stripW = 0.0035;
private _pulse = (floor (diag_tickTime * 2)) mod 2 == 0;
private _screenMargin = 0.005 * safeZoneW;
// Where the camera feed hangs from: [right edge, bottom], the bottom right corner
private _camAnchor = [safeZoneX + safeZoneW - _screenMargin, safeZoneY + safeZoneH * 0.98];

private _frame = createHashMap;
_frame set ["unit", _unit];
_frame set ["compass", solar_60th_hud_compass];

// Squad: [unit, colour, down]
private _group = group _unit;
private _leader = leader _group;
private _squad = (units _group) select {alive _x} apply {
    private _color = _teamColors getOrDefault [assignedTeam _x, _teamColors get "MAIN"];
    [_x, _color, _x getVariable ["ACE_isUnconscious", false]]
};
_frame set ["squad", _squad];

// Radar
if (solar_60th_hud_radar) then {
    private _range = solar_60th_hud_radarRange;
    private _posX = safeZoneX + solar_60th_hud_radarX * safeZoneW;
    private _posY = safeZoneY + solar_60th_hud_radarY * safeZoneH;
    private _sideH = 0.13 * safeZoneH * _s;
    private _sideW = _sideH / _aspect;
    private _listW = 0.1 * safeZoneW * _s;
    private _w = _stripW + _pad + _sideW + _pad + _listW + _pad;
    // Keep it on screen: its width depends on screen shape and scale
    _posX = _posX min (safeZoneX + safeZoneW - _w - _screenMargin);
    private _innerX = _posX + _stripW + _pad;

    // Title
    private _down = {_x select 2} count _squad;
    private _title = format [
        "<t size='%1' font='RobotoCondensedBold' color='%2'>SQUAD</t><t size='%1' color='%2'>  //  %3</t>",
        _s * 0.95, _headerHex, (groupId _group) call _fnc_escape
    ];
    if (_down > 0) then {
        _title = _title + format ["<t size='%1' align='right' font='RobotoCondensedBold' color='%2'>%3 DOWN</t>", _s * 0.85, _warningHex, _down];
    };
    private _titleH = [_controls get "radarTitle", _title, _innerX, _posY + _pad, _w - _stripW - 2 * _pad] call _fnc_setText;
    private _scopeTop = _posY + _pad + _titleH + _gap;

    // Scope
    private _scopeX = _innerX;
    [_controls get "radarScope", [0, 0, 0, 0.35], [_scopeX, _scopeTop, _sideW, _sideH]] call _fnc_setBox;
    private _ox = _scopeX + _sideW / 2;
    private _oy = _scopeTop + _sideH / 2;
    [_controls get "radarAxisV", [_accent, 0.15] call _fnc_rgba, [_ox, _scopeTop, pixelW, _sideH]] call _fnc_setBox;
    [_controls get "radarAxisH", [_accent, 0.15] call _fnc_rgba, [_scopeX, _oy, _sideW, pixelH]] call _fnc_setBox;
    // Half range square
    private _halfW = _sideW / 4;
    private _halfH = _sideH / 4;
    (_controls get "radarRing") params ["_ringTop", "_ringBottom", "_ringLeft", "_ringRight"];
    private _ringColor = [_accent, 0.25] call _fnc_rgba;
    [_ringTop, _ringColor, [_ox - _halfW, _oy - _halfH, 2 * _halfW, pixelH]] call _fnc_setBox;
    [_ringBottom, _ringColor, [_ox - _halfW, _oy + _halfH, 2 * _halfW, pixelH]] call _fnc_setBox;
    [_ringLeft, _ringColor, [_ox - _halfW, _oy - _halfH, pixelW, 2 * _halfH]] call _fnc_setBox;
    [_ringRight, _ringColor, [_ox + _halfW, _oy - _halfH, pixelW, 2 * _halfH]] call _fnc_setBox;
    [
        _controls get "radarRangeLabel",
        format ["<t size='%1' color='%2'>%3m</t>", _s * 0.6, _headerHex, round _range],
        _scopeX + pixelW * 3, _scopeTop + pixelH * 2, _sideW / 2
    ] call _fnc_setText;

    // Where the frame draws blips: centre, metres to screen, half size
    _frame set ["radar", [_ox, _oy, (_sideW / 2) / _range, (_sideH / 2) / _range, _sideW / 2, _sideH / 2, _range, _s]];

    // Squad list: you and your leader first, then squad order
    private _listX = _scopeX + _sideW + _pad;
    private _lines = [];
    private _ordered = [_squad select {(_x select 0) == _leader}, _squad select {(_x select 0) != _leader}];
    _ordered = (_ordered select 0) + (_ordered select 1);
    {
        _x params ["_member", "_color", "_isDown"];
        private _name = name _member;
        if (count _name > 16) then {_name = (_name select [0, 14]) + ".."};
        private _tags = "";
        if (_member == _leader) then {_tags = _tags + " SL"};
        if ((_member getVariable ["ace_medical_medicClass", parseNumber (_member getUnitTrait "medic")]) > 0) then {_tags = _tags + " MED"};
        private _right = switch (true) do {
            case (_isDown): {format ["<t color='%1' font='RobotoCondensedBold'>DOWN</t>", _warningHex]};
            case (_member == _unit): {format ["<t color='%1'>YOU</t>", _headerHex]};
            default {format ["<t color='%1'>%2m</t>", _headerHex, round (_unit distance _member)]};
        };
        _lines pushBack format [
            "<t size='%1' font='%2' color='%3'>%4</t><t size='%5' color='%6'>%7</t><t size='%5' align='right'>%8</t>",
            _s * 0.8, ["RobotoCondensed", "RobotoCondensedBold"] select (_member == _unit),
            [_color call _fnc_hex, _warningHex] select _isDown, _name call _fnc_escape,
            _s * 0.6, _headerHex, _tags, _right
        ];
    } forEach (_ordered select [0, 10]);
    if (count _ordered > 10) then {
        _lines pushBack format ["<t size='%1' color='%2'>+%3 MORE</t>", _s * 0.6, _headerHex, count _ordered - 10];
    };
    private _listH = [_controls get "radarList", _lines joinString "<br/>", _listX, _scopeTop, _listW] call _fnc_setText;

    private _h = (_scopeTop - _posY) + (_sideH max _listH) + _pad;
    [_controls get "radarBg", solar_60th_hud_colorBackground, [_posX, _posY, _w, _h]] call _fnc_setBox;
    [_controls get "radarStrip", [_accent, 1] call _fnc_rgba, [_posX, _posY, _stripW, _h]] call _fnc_setBox;
    (_controls get "radarYou") ctrlShow true;
} else {
    "radar" call _fnc_hide;
};

// Weapon panel
//   PRIMARY ........................ [ AUTO ]
//   <weapon name>
//   28 / 30 ....................... 6 MAGS
//   ammo bar
//   ---------------------------------------
//   ZERO 100m  //  RGO GRENADE x2
private _panelW = 0.21 * safeZoneW * _s;
private _weaponX = (safeZoneX + solar_60th_hud_weaponX * safeZoneW) min (safeZoneX + safeZoneW - _panelW - _screenMargin);
private _weaponY = safeZoneY + solar_60th_hud_weaponY * safeZoneH;
private _useWeapon = isNull objectParent _unit || {_unit call CBA_fnc_canUseWeapon};
if (solar_60th_hud_weapon && {_useWeapon}) then {
    private _padX = 0.01 * _s;
    private _padY = 0.009 * _s;
    private _lineGap = 0.006 * _s;
    private _innerX = _weaponX + _stripW + _padX;
    private _innerW = _panelW - _stripW - 2 * _padX;
    private _weapon = currentWeapon _unit;
    private _y = _weaponY + _padY;

    private _nameLine = "";
    private _ammoLine = "";
    private _ammo = 0;
    private _capacity = 0;
    if (_weapon == "") then {
        _nameLine = format ["<t size='%1' font='RobotoCondensedBold' color='%2'>UNARMED</t>", _s * 0.95, _headerHex];
    } else {
        private _config = configFile >> "CfgWeapons" >> _weapon;
        private _mode = currentWeaponMode _unit;
        private _modeType = getText (_config >> _mode >> "textureType");
        if (_modeType == "") then {_modeType = getText (_config >> "textureType")};
        private _modeName = switch (toLower _modeType) do {
            case "semi": {"SEMI"};
            case "fullauto": {"AUTO"};
            case "burst": {"BURST"};
            case "dual": {"DUAL"};
            default {toUpper ([_mode, ""] select (_mode == "this"))};
        };
        private _slot = switch (_weapon) do {
            case (primaryWeapon _unit): {"PRIMARY"};
            case (handgunWeapon _unit): {"SIDEARM"};
            case (secondaryWeapon _unit): {"LAUNCHER"};
            default {"WEAPON"};
        };
        _nameLine = format [
            "<t size='%1' color='%2'>%3</t><t size='%4' align='right' font='RobotoCondensedBold' color='%5'>[ %6 ]</t><br/><t size='%7' font='RobotoCondensedBold' color='%8'>%9</t>",
            _s * 0.6, _headerHex, _slot, _s * 0.7, _accent call _fnc_hex, _modeName,
            _s * 0.95, _textHex, (getText (_config >> "displayName")) call _fnc_escape
        ];

        private _magazine = currentMagazine _unit;
        _ammo = _unit ammo (currentMuzzle _unit);
        _capacity = getNumber (configFile >> "CfgMagazines" >> _magazine >> "count");

        // Spare magazines: any magazine in the inventory this weapon can load
        private _compatibleCache = missionNamespace getVariable ["solar_60th_hud_compatible", createHashMap];
        private _compatible = _compatibleCache getOrDefault [_weapon, []];
        if (_compatible isEqualTo []) then {
            _compatible = (compatibleMagazines _weapon) apply {toLower _x};
            _compatibleCache set [_weapon, _compatible];
            solar_60th_hud_compatible = _compatibleCache;
        };
        private _spare = {(toLower _x) in _compatible} count (magazines _unit);

        private _low = _capacity > 0 && {_ammo <= _capacity * 0.25};
        _ammoLine = format [
            "<t size='%1' font='RobotoCondensedBold' color='%2'>%3</t><t size='%4' color='%5'>  / %6</t><t size='%7' align='right' font='RobotoCondensedBold' color='%8'>%9</t>",
            _s * 2.1, [_textHex, _warningHex] select _low, _ammo, _s * 0.8, _headerHex, _capacity,
            _s * 1.3, [_textHex, _warningHex] select (_spare == 0), _spare
        ] + format ["<t size='%1' align='right' color='%2'> MAGS</t>", _s * 0.65, _headerHex];
    };

    _y = _y + ([_controls get "weaponName", _nameLine, _innerX, _y, _innerW] call _fnc_setText) + _lineGap;

    if (_ammoLine != "") then {
        _y = _y + ([_controls get "weaponAmmo", _ammoLine, _innerX, _y, _innerW] call _fnc_setText) + _lineGap * 0.5;

        // Ammo bar: one segment per round up to 30, otherwise each segment is a share of the magazine
        private _bar = _controls get "weaponBar";
        private _segments = (_capacity min (count _bar)) max 1;
        private _perSegment = (_capacity max 1) / _segments;
        private _lit = ceil (_ammo / _perSegment);
        private _segmentGap = pixelW * 2;
        private _segmentW = (_innerW - (_segments - 1) * _segmentGap) / _segments;
        private _segmentH = 5 * _s * pixelH;
        private _low = _ammo <= _capacity * 0.25;
        {
            if (_forEachIndex < _segments) then {
                private _color = if (_forEachIndex < _lit) then {
                    [[_accent, solar_60th_hud_colorWarning] select _low, 1] call _fnc_rgba
                } else {
                    [1, 1, 1, 0.1]
                };
                [_x, _color, [_innerX + _forEachIndex * (_segmentW + _segmentGap), _y, _segmentW, _segmentH]] call _fnc_setBox;
            } else {
                _x ctrlShow false;
            };
        } forEach _bar;
        _y = _y + _segmentH + _lineGap;
    } else {
        (_controls get "weaponAmmo") ctrlShow false;
        {_x ctrlShow false} forEach (_controls get "weaponBar");
    };

    // Divider, then zeroing and grenade
    [_controls get "weaponDivider", [_accent, 0.25] call _fnc_rgba, [_innerX, _y, _innerW, pixelH]] call _fnc_setBox;
    _y = _y + pixelH + _lineGap;

    private _info = [];
    if (_weapon != "") then {
        private _zero = currentZeroing _unit;
        if (_zero isEqualType []) then {_zero = _zero param [0, 0]};
        if (_zero > 0) then {_info pushBack format ["ZERO %1m", round _zero]};
    };
    private _throwable = currentThrowable _unit;
    if (_throwable isNotEqualTo []) then {
        private _grenade = _throwable select 0;
        private _grenadeName = getText (configFile >> "CfgMagazines" >> _grenade >> "displayNameShort");
        if (_grenadeName == "") then {_grenadeName = getText (configFile >> "CfgMagazines" >> _grenade >> "displayName")};
        _info pushBack format ["%1 x%2", toUpper _grenadeName, {_x == _grenade} count (magazines _unit)];
    } else {
        _info pushBack "NO GRENADES";
    };
    _y = _y + ([
        _controls get "weaponInfo",
        format ["<t size='%1' color='%2'>%3</t>", _s * 0.65, _headerHex, (_info apply {_x call _fnc_escape}) joinString "     //     "],
        _innerX, _y, _innerW
    ] call _fnc_setText);

    private _h = _y - _weaponY + _padY;
    [_controls get "weaponBg", solar_60th_hud_colorBackground, [_weaponX, _weaponY, _panelW, _h]] call _fnc_setBox;
    [_controls get "weaponStrip", [_accent, 1] call _fnc_rgba, [_weaponX, _weaponY, _stripW, _h]] call _fnc_setBox;
} else {
    "weapon" call _fnc_hide;
};

// Camera feed, in the bottom right corner
if (!isNull _camTarget) then {
    private _camW = solar_60th_hud_camWidth * safeZoneW;
    private _camX = (_camAnchor select 0) - _camW;
    private _innerX = _camX + _stripW + _pad;
    private _innerW = _camW - _stripW - 2 * _pad;
    private _feedH = (_innerW / 2) * _aspect; // the feed renders at 2:1
    private _status = solar_60th_hud_camStatus;

    private _titleText = format [
        "<t size='%1' font='RobotoCondensedBold' color='%2'>CAM</t><t size='%1' color='%2'>  //  </t><t size='%1' font='RobotoCondensedBold' color='%3'>%4</t><t size='%5' align='right' color='%2'>%6</t>",
        _s * 0.8, _headerHex, _textHex, (name _camTarget) call _fnc_escape, _s * 0.7,
        [format ["%1m", round (_unit distance _camTarget)], "OFFLINE"] select (_status != "")
    ];
    // Measure the title first, then stack title and feed upwards from the anchor
    private _titleCtrl = _controls get "camTitle";
    private _titleH = [_titleCtrl, _titleText, _innerX, 0, _innerW] call _fnc_setText;
    private _h = _pad + _titleH + _gap + _feedH + _pad;
    private _top = (_camAnchor select 1) - _gap - _h;

    [_titleCtrl, _titleText, _innerX + 0.012 * _s, _top + _pad, _innerW - 0.012 * _s] call _fnc_setText;
    private _dotH = 0.008 * _s;
    [_controls get "camDot", [[1, 0.2, 0.2], [0.25, 1] select (_pulse && {_status == ""})] call _fnc_rgba, [_innerX, _top + _pad + (_titleH - _dotH) / 2, _dotH / _aspect, _dotH]] call _fnc_setBox;

    private _feedY = _top + _pad + _titleH + _gap;
    private _feed = _controls get "camFeed";
    _feed ctrlSetPosition [_innerX, _feedY, _innerW, _feedH];
    _feed ctrlCommit 0;
    _feed ctrlShow (_status == "");

    private _statusCtrl = _controls get "camStatus";
    if (_status == "") then {
        _statusCtrl ctrlShow false;
    } else {
        _statusCtrl ctrlSetStructuredText parseText format [
            "<t size='%1' align='center' font='RobotoCondensedBold' color='%2'>%3</t>", _s * 0.9, _warningHex, _status
        ];
        _statusCtrl ctrlSetPosition [_innerX, _feedY + _feedH / 2 - 0.025 * _s, _innerW, 0.05 * _s];
        _statusCtrl ctrlCommit 0;
        _statusCtrl ctrlShow true;
    };

    [_controls get "camBg", solar_60th_hud_colorBackground, [_camX, _top, _camW, _h]] call _fnc_setBox;
    [_controls get "camStrip", [_accent, 1] call _fnc_rgba, [_camX, _top, _stripW, _h]] call _fnc_setBox;
} else {
    "cam" call _fnc_hide;
};

solar_60th_hud_frame = _frame;
