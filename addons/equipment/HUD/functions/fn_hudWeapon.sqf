/*
 * The Weapon panel ([WPN-SYS]): slot and fire mode, weapon, ammo and spare magazines, zeroing and grenade, and the
 * stowed second primary. Also uses _useWeapon (off in vehicle seats that can't use your own weapons).
 *
 * Runs inside fn_hudUpdate (call) and uses the locals it sets up: _unit, _controls, the colours, sizes, _frame,
 * _squad and the _fnc_ panel helpers.
 */
// Set by fn_hudUpdate
#pragma hemtt ignore_variables ["_accent", "_controls", "_gap", "_headerHex", "_s", "_screenMargin", "_stripW", "_tabH", "_tabW", "_textHex", "_unit", "_useWeapon", "_warningHex", "_fnc_escape", "_fnc_footer", "_fnc_frame", "_fnc_hex", "_fnc_hide", "_fnc_rgba", "_fnc_setBox", "_fnc_setText", "_fnc_tab"]
// Weapon panel
//   PRIMARY ........................ [ AUTO ]
//   <weapon name>
//   28 / 30 ....................... 6 MAGS
//   ammo bar
//   ---------------------------------------
//   ZERO 100m  //  RGO GRENADE x2
// Width and Height (addon options) stretch the panel on top of HUD Scale: width sets how wide it is, height scales
// its text, gaps and ammo bar. The tab and footer stay at HUD Scale
private _panelW = 0.21 * safeZoneW * _s * solar_60th_hud_weaponWidth;
private _ws = _s * solar_60th_hud_weaponHeight;
("solar_60th_hud_weapon_grid" call solar_60th_fnc_hudLayout) params ["_weaponX", "_weaponY"];
_weaponX = _weaponX min (safeZoneX + safeZoneW - _panelW - _screenMargin);
if (solar_60th_hud_weapon && {_useWeapon}) then {
    private _padX = 0.01 * _s;
    private _padY = 0.009 * _ws;
    private _lineGap = 0.006 * _ws;
    private _innerX = _weaponX + _stripW + _padX;
    private _innerW = _panelW - _stripW - 2 * _padX;
    private _weapon = currentWeapon _unit;
    private _y = _weaponY + _padY;

    private _headerLine = "";
    private _nameLine = "";
    private _ammoLine = "";
    private _ammo = 0;
    private _capacity = 0;
    if (_weapon == "") then {
        _nameLine = format ["<t size='%1' font='PuristaBold' color='%2'>UNARMED</t>", _ws * 0.95, _headerHex];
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
        _headerLine = format [
            "<t size='%1' font='PuristaMedium' color='%2'>%3</t><t size='%4' align='right' font='PuristaBold' color='%5'>[ %6 ]</t>",
            _ws * 0.65, _headerHex, _slot, _ws * 0.7, _accent call _fnc_hex, _modeName
        ];
        _nameLine = format [
            "<t size='%1' font='PuristaSemibold' color='%2'>%3</t>",
            _ws * 0.9, _textHex, toUpper ((getText (_config >> "displayName")) call _fnc_escape)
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
            "<t size='%1' font='PuristaBold' color='%2'>%3</t><t size='%4' font='PuristaMedium' color='%5'>  / %6</t><t size='%7' align='right' font='PuristaBold' color='%8'>%9</t>",
            _ws * 2.1, [_textHex, _warningHex] select _low, _ammo, _ws * 0.8, _headerHex, _capacity,
            _ws * 1.3, [_textHex, _warningHex] select (_spare == 0), _spare
        ] + format ["<t size='%1' align='right' font='PuristaMedium' color='%2'> MAGS</t>", _ws * 0.65, _headerHex];
    };

    // Header: WPN-SYS tab, then the slot and fire mode
    ["weapon", _innerX, _y, "WPN-SYS"] call _fnc_tab;
    private _headerCtrl = _controls get "weaponHeader";
    private _headerX = _innerX + _tabW + _gap;
    private _headerW = _innerW - _tabW - _gap;
    private _headerH = [_headerCtrl, _headerLine, _headerX, _y, _headerW] call _fnc_setText;
    private _rowH = _headerH max _tabH;
    _headerCtrl ctrlSetPosition [_headerX, _y + (_rowH - _headerH) / 2, _headerW, _headerH];
    _headerCtrl ctrlCommit 0;
    _y = _y + _rowH + _lineGap;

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
        private _segmentH = 5 * _ws * pixelH;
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
        format ["<t size='%1' font='PuristaSemibold' color='%2'>%3</t>", _ws * 0.8, _textHex, (_info apply {_x call _fnc_escape}) joinString "     //     "],
        _innerX, _y, _innerW
    ] call _fnc_setText);

    // Two Primary Weapons: the primary on your back and the key that swaps to it
    private _stowedCtrl = _controls get "weaponStowed";
    private _stowedInfo = _unit getVariable [
        ["solar_60th_twoPrimary_secondPrimaryInfo", "solar_60th_twoPrimary_primaryPrimaryInfo"] select (_unit getVariable ["solar_60th_twoPrimary_secondPrimaryEquipped", false]),
        []
    ];
    private _stowed = if (_stowedInfo isEqualType [] && {count _stowedInfo == 7}) then {_stowedInfo param [0, "", [""]]} else {""};
    if (_stowed != "") then {
        private _stowedLine = format [
            "<t size='%1' font='PuristaMedium' color='%2'>STOWED  </t><t size='%1' font='PuristaSemibold' color='%3'>%4</t>",
            _ws * 0.75, _headerHex, _textHex, toUpper ((getText (configFile >> "CfgWeapons" >> _stowed >> "displayName")) call _fnc_escape)
        ];
        private _key = ["60th Solar Detachment", "solar_60th_twoPrimary_SwitchToSecondPrimary"] call solar_60th_fnc_uiKeyName;
        if (_key != "") then {
            _stowedLine = _stowedLine + format ["<t size='%1' align='right' font='PuristaMedium' color='%2'>[%3]</t>", _ws * 0.75, _accent call _fnc_hex, toUpper _key];
        };
        _y = _y + _lineGap * 0.5;
        _y = _y + ([_stowedCtrl, _stowedLine, _innerX, _y, _innerW] call _fnc_setText);
    } else {
        _stowedCtrl ctrlShow false;
    };

    _y = _y + _lineGap;
    _y = _y + (["weapon", _innerX, _y, _innerW, "WEAPON SYSTEMS"] call _fnc_footer);
    private _h = _y - _weaponY + _padY;
    ["weapon", _weaponX, _weaponY, _panelW, _h] call _fnc_frame;
} else {
    "weapon" call _fnc_hide;
};
