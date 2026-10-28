/*
 * Shows, hides and refreshes the 60th HUD. Called 5 times a second by the loop in fn_hudInit.
 * Only shows while wearing a helmet with solar_60th_hud = 1 (solar_60th_fnc_hudCanUse), and hides while looking
 * through binoculars. Downed squad members only show as DOWN to medics (solar_60th_fnc_hudIsMedic).
 * Lays out the panels, fills in the squad list, weapon panel and camera feed, runs the helmet cam, and hands the
 * compass and radar what they need to draw every frame (solar_60th_hud_frame, drawn by solar_60th_fnc_hudFrame).
 *
 * Clone helmet style: every panel sits in accent corner brackets with an accent header tab.
 *
 * Radar:   [SQD-NET] <callsign> ... <n> DOWN
 *          Heading-up scope with a glowing disc, a heading dial and your view cone, squad members as arrows in their
 *          fireteam colour pointing where they face, and a squad list beside it: name, SL / MED tags, distance, DOWN
 * Notify:  [NTF-SYS] STATUS, then your SR and LR radio channels (TFAR), the wrist rocket while wearing the ARC vest
 *          (READY / EMPTY, spares, fire key or reload key), then a row per entry in the helmet's
 *          solar_60th_hud_notify[] with a four cell meter (green, yellow, red, black) with the state in effect lit
 *          (Airborne: the airborne condition). Sits on top of the radar until moved
 * Weapon:  [WPN-SYS] <slot> ........ [ <fire mode> ]
 *          <weapon>
 *          <ammo> / <capacity> .... <n> MAGS, with an ammo bar
 *          ZERO <m>  //  <grenade> x<n>
 *          STOWED <second primary> ......... [<swap key>] (Two Primary Weapons, while one is stowed)
 * Camera:  [HLM-CAM] <live dot> <name> ..... <distance>, then their helmet cam feed, or why there isn't one.
 *          Bottom right corner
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

// Looking through binoculars: the 60th HUD steps aside and vanilla info comes back for their bearing and distance
// readout. DUI stays hidden
private _binocular = binocular _unit;
private _inBinoculars = _binocular != "" && {cameraView == "GUNNER"} && {currentWeapon _unit == _binocular};
// In a vehicle seat that can't use your own weapons the weapon panel is off, so vanilla info stays for the turret
private _useWeapon = isNull objectParent _unit || {_unit call CBA_fnc_canUseWeapon};
[_show, _inBinoculars, _useWeapon] call solar_60th_fnc_hudHideOthers;
if (_inBinoculars) then {_show = false};

// TFAR's transmitting hint steps aside while the Status panel shows your transmissions, and comes back (if the player
// has it on) whenever the panel is gone. The TFAR Transmit Notification option keeps it on alongside the panel
if (!isNil "TFAR_showTransmittingHint") then {
    TFAR_showTransmittingHint = (["TFAR_showTransmittingHint"] call CBA_settings_fnc_get)
        && {solar_60th_hud_tfarHint || {!(_show && solar_60th_hud_notifications)}};
};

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

// Shared UI building blocks (equipment\UI)
private _fnc_hex = solar_60th_fnc_uiHex;
private _fnc_rgba = solar_60th_fnc_uiRGBA;
private _fnc_escape = solar_60th_fnc_uiEscape;
private _fnc_setText = solar_60th_fnc_uiSetText;
private _fnc_setBox = solar_60th_fnc_uiSetBox;
private _fnc_setPicture = solar_60th_fnc_uiSetPicture;

// Colours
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

// Footer strip inside a panel's brackets (60TH // SD, the panel's name in Aurebesh). Returns its height
private _fnc_footer = {
    params ["_prefix", "_left", "_top", "_width", "_caption"];
    [
        _controls get (_prefix + "Aure"), _left, _top, _width, _caption,
        solar_60th_hud_colorHeader, _accent, _s * 0.5, _s * 0.6
    ] call solar_60th_fnc_uiFooter
};
// Panel frame: background, holo scan line, accent rule and corner brackets
private _fnc_frame = {
    params ["_prefix", "_left", "_top", "_width", "_height"];
    [
        _controls get (_prefix + "Bg"), _controls get (_prefix + "Scan"), _controls get (_prefix + "Rule"),
        _controls get (_prefix + "Brackets"), [_left, _top, _width, _height],
        solar_60th_hud_colorBackground, _accent, 0.012 * _s
    ] call solar_60th_fnc_uiPanel;
};
// Header tab: the panel's code in dark letters on an accent block (SQD-NET, WPN-SYS, HLM-CAM)
private _fnc_tab = {
    params ["_prefix", "_left", "_top", "_label"];
    [
        _controls get (_prefix + "Tab"), _controls get (_prefix + "TabText"), [_left, _top, _tabW, _tabH], _label, _accent, _s * 0.7
    ] call solar_60th_fnc_uiTab;
};
// Hides every control of a part, by key prefix ("radar", "weapon", "cam")
private _fnc_hide = {
    params ["_prefix"];
    (((keys _controls) select {(_x find _prefix) == 0}) apply {_controls get _x}) call solar_60th_fnc_uiHide;
};

private _s = solar_60th_hud_scale;
private _aspect = pixelH / pixelW; // x units to y units for the same number of pixels
private _pad = 0.006 * _s;
private _gap = 0.004 * _s;
private _stripW = 0.0035; // inset from a panel's left edge, clear of the corner brackets
private _tabW = 0.08 * _s;
private _tabH = 0.028 * _s;
private _pulse = (floor (diag_tickTime * 2)) mod 2 == 0;
private _screenMargin = 0.005 * safeZoneW;
// Positions come from the layout editor (Options > Game > Layout), see solar_60th_fnc_hudLayout

private _frame = createHashMap;
_frame set ["unit", _unit];
_frame set ["compass", solar_60th_hud_compass];
// Read from the layout editor here, five times a second, instead of every frame
_frame set ["compassLayout", "solar_60th_hud_compass_grid" call solar_60th_fnc_hudLayout];

// Squad: [unit, colour, down]. Only medics see who is down (solar_60th_fnc_hudIsMedic)
private _group = group _unit;
private _leader = leader _group;
private _medic = [_unit] call solar_60th_fnc_hudIsMedic;
private _squad = (units _group) select {alive _x} apply {
    private _color = _teamColors getOrDefault [assignedTeam _x, _teamColors get "MAIN"];
    [_x, _color, _medic && {_x getVariable ["ACE_isUnconscious", false]}]
};
_frame set ["squad", _squad];

// Radar
private _radarPos = []; // [x, y, w], for the Notifications panel to sit on
if (solar_60th_hud_radar) then {
    private _range = solar_60th_hud_radarRange;
    ("solar_60th_hud_radar_grid" call solar_60th_fnc_hudLayout) params ["_posX", "_posY"];
    private _sideH = 0.13 * safeZoneH * _s;
    private _sideW = _sideH / _aspect;
    private _listW = 0.1 * safeZoneW * _s;
    private _w = _stripW + _pad + _sideW + _pad + _listW + _pad;
    // Keep it on screen: its width depends on screen shape and scale
    _posX = _posX min (safeZoneX + safeZoneW - _w - _screenMargin);
    _radarPos = [_posX, _posY, _w];
    private _innerX = _posX + _stripW + _pad;

    // Header: SQD-NET tab, then the callsign and how many are down
    private _down = {_x select 2} count _squad;
    ["radar", _innerX, _posY + _pad, "SQD-NET"] call _fnc_tab;
    private _title = format [
        "<t size='%1' font='PuristaMedium' color='%2'>%3</t>",
        _s * 0.85, _headerHex, toUpper ((groupId _group) call _fnc_escape)
    ];
    if (_down > 0) then {
        _title = _title + format ["<t size='%1' align='right' font='PuristaBold' color='%2'>%3 DOWN</t>", _s * 0.8, _warningHex, _down];
    };
    private _titleX = _innerX + _tabW + _gap;
    private _titleW = _w - _stripW - 2 * _pad - _tabW - _gap;
    private _titleH = [_controls get "radarTitle", _title, _titleX, _posY + _pad, _titleW] call _fnc_setText;
    private _rowH = _titleH max _tabH;
    (_controls get "radarTitle") ctrlSetPosition [_titleX, _posY + _pad + (_rowH - _titleH) / 2, _titleW, _titleH];
    (_controls get "radarTitle") ctrlCommit 0;
    private _scopeTop = _posY + _pad + _rowH + _gap;

    // Scope: glowing disc, the heading dial (turned to north by the frame) and your view cone
    private _scopeX = _innerX;
    private _ox = _scopeX + _sideW / 2;
    private _oy = _scopeTop + _sideH / 2;
    [_controls get "radarDisc", [_accent, 0.12] call _fnc_rgba, [_scopeX, _scopeTop, _sideW, _sideH]] call _fnc_setPicture;
    [_controls get "radarSweep", [_accent, 0.14] call _fnc_rgba, [_scopeX, _scopeTop, _sideW, _sideH]] call _fnc_setPicture;
    [_controls get "radarDial", [_accent, 0.6] call _fnc_rgba, [_scopeX, _scopeTop, _sideW, _sideH]] call _fnc_setPicture;
    [_controls get "radarCone", [_accent, 0.3] call _fnc_rgba, [_ox - _sideW / 4, _oy - _sideH / 4, _sideW / 2, _sideH / 2]] call _fnc_setPicture;
    [
        _controls get "radarRangeLabel",
        format ["<t size='%1' font='PuristaMedium' color='%2'>%3M</t>", _s * 0.6, _headerHex, round _range],
        _scopeX + pixelW * 3, _scopeTop + pixelH * 2, _sideW / 2
    ] call _fnc_setText;

    // Where the frame draws blips: centre, metres to screen (range sits on the dial's outer ring, 90% out), half size
    private _ringW = 0.9 * _sideW / 2;
    private _ringH = 0.9 * _sideH / 2;
    _frame set ["radar", [_ox, _oy, _ringW / _range, _ringH / _range, _ringW, _ringH, _range, _s]];

    // Squad list: you and your leader first, then squad order
    private _listX = _scopeX + _sideW + _pad;
    private _lines = [];
    private _ordered = [_squad select {(_x select 0) == _leader}, _squad select {(_x select 0) != _leader}];
    _ordered = (_ordered select 0) + (_ordered select 1);
    {
        _x params ["_member", "_color", "_isDown"];
        private _name = toUpper name _member;
        if (count _name > 16) then {_name = (_name select [0, 14]) + ".."};
        private _tags = "";
        if (_member == _leader) then {_tags = _tags + " SL"};
        if ((_member getVariable ["ace_medical_medicClass", parseNumber (_member getUnitTrait "medic")]) > 0) then {_tags = _tags + " MED"};
        private _right = switch (true) do {
            case (_isDown): {format ["<t color='%1' font='PuristaBold'>DOWN</t>", _warningHex]};
            case (_member == _unit): {format ["<t color='%1'>YOU</t>", _headerHex]};
            default {format ["<t color='%1'>%2M</t>", _headerHex, round (_unit distance _member)]};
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

    private _footerTop = _scopeTop + (_sideH max _listH) + _gap;
    private _footerH = ["radar", _innerX, _footerTop, _w - _stripW - 2 * _pad, "SQUAD NET"] call _fnc_footer;
    private _h = (_footerTop - _posY) + _footerH + _pad;
    ["radar", _posX, _posY, _w, _h] call _fnc_frame;
    (_controls get "radarYou") ctrlShow true;
} else {
    "radar" call _fnc_hide;
};

// Notifications
//   [NTF-SYS] STATUS
//   | SR ............. CH 1  45.3 MHZ  ALT 3
//   | LR ................. CH 2  52.1 MHZ
//   | AIRBORNE ................ [G][Y][R][B]
// Every HUD helmet gets the SR and LR rows (TFAR): your active radio's channel, frequency and additional channel, or
// NO RADIO. While you transmit the row goes the TX colour and pulses with TX (or TX ALT), standing in for TFAR's
// transmitting hint. While someone else transmits on its channel it pulses in the RX colour with RX (or RX ALT). Then a row per entry in the helmet's solar_60th_hud_notify[], each with a meter of the four states (green,
// yellow, red, black) with the one in effect lit, outlined and glowing. Every row has a stripe down its left edge, in
// its status colour or the accent for radios. Black is drawn charcoal with a white outline so it shows on the dark
// panel. A row flashes for 10 seconds after it changes. Sits on top of the radar, at the radar's width, until it's
// moved in the layout editor
if (solar_60th_hud_notifications) then {
    // [key, label, status 0 green / 1 yellow / 2 red / 3 black, or -1 for a readout row, readout, readout is off,
    //  signal: "", TX / TX ALT (you're transmitting) or RX / RX ALT (someone else is)]
    private _rows = [];

    // Radios: channels are 0 based in TFAR, shown 1 based like the radio screens
    if (!isNil "TFAR_fnc_activeSwRadio") then {
        // CH <n>  <frequency> MHZ, plus ALT <n>  <frequency> when an additional channel is set
        private _fnc_channel = {
            params ["_radio", "_channel", ["_frequency", ""], ["_additional", -1]];
            private _text = format [
                "<t font='PuristaBold' color='%1'>CH %2</t><t font='PuristaMedium' color='%3'>  %4 MHZ</t>",
                _textHex, _channel + 1, _headerHex, _frequency
            ];
            if (_additional isEqualType 0 && {_additional >= 0}) then {
                _text = _text + format [
                    "<t font='PuristaMedium' color='%1'>  ALT %2</t><t font='PuristaMedium' color='%3'>  %4</t>",
                    _accent call _fnc_hex, _additional + 1, _headerHex, [_radio, _additional + 1] call TFAR_fnc_getChannelFrequency
                ];
            };
            _text
        };
        private _none = format ["<t font='PuristaMedium' color='%1'>NO RADIO</t>", _headerHex];
        // Who else is transmitting: drop anyone who has gone (left, died) without releasing
        {
            if (!alive (_y select 0)) then {solar_60th_hud_rx deleteAt _x};
        } forEach +solar_60th_hud_rx;

        // The row's signal tag: TX (or TX ALT on the additional channel) while you have that radio keyed, otherwise RX
        // (or RX ALT) while someone else in range is transmitting on its channel or additional channel with its code
        private _fnc_signal = {
            params ["_key", "_radio", "_channel", "_additional", "_code"];
            if (_key in solar_60th_hud_tx) exitWith {["TX", "TX ALT"] select (solar_60th_hud_tx get _key)};
            private _frequency = [_radio, _channel + 1] call TFAR_fnc_getChannelFrequency;
            private _altFrequency = "";
            if (_additional isEqualType 0 && {_additional >= 0}) then {
                _altFrequency = [_radio, _additional + 1] call TFAR_fnc_getChannelFrequency;
            };
            private _main = false;
            private _alt = false;
            {
                _y params ["_speaker", "_txFrequency", "_txCode", "_range"];
                if (_speaker != _unit && {_txCode == _code} && {_range <= 0 || {_unit distance _speaker <= _range}}) then {
                    if (_txFrequency == _frequency) then {_main = true};
                    if (_txFrequency == _altFrequency) then {_alt = true};
                };
            } forEach solar_60th_hud_rx;
            switch (true) do {
                case (_main): {"RX"};
                case (_alt): {"RX ALT"};
                default {""};
            }
        };

        // Active SR: a radio classname, "" without one
        private _sr = "";
        if (call TFAR_fnc_haveSWRadio) then {
            _sr = [call TFAR_fnc_activeSwRadio] param [0, "", [""]];
        };
        if (_sr == "") then {
            _rows pushBack ["radioSR", "SR", -1, _none, true, ""];
        } else {
            private _channel = _sr call TFAR_fnc_getSwChannel;
            private _additional = _sr call TFAR_fnc_getAdditionalSwChannel;
            _rows pushBack ["radioSR", "SR", -1, [_sr, _channel, _sr call TFAR_fnc_getSwFrequency, _additional] call _fnc_channel, false,
                ["SR", _sr, _channel, _additional, _sr call TFAR_fnc_getSwRadioCode] call _fnc_signal];
        };

        // Active LR: [radio object, radio ID], [] without one
        private _lr = [];
        if (call TFAR_fnc_haveLRRadio) then {
            _lr = [call TFAR_fnc_activeLrRadio] param [0, [], [[]]];
        };
        if !(_lr isEqualTypeArray [objNull, ""]) then {
            _rows pushBack ["radioLR", "LR", -1, _none, true, ""];
        } else {
            private _channel = _lr call TFAR_fnc_getLrChannel;
            private _additional = _lr call TFAR_fnc_getAdditionalLrChannel;
            _rows pushBack ["radioLR", "LR", -1, [_lr, _channel, _lr call TFAR_fnc_getLrFrequency, _additional] call _fnc_channel, false,
                ["LR", _lr, _channel, _additional, _lr call TFAR_fnc_getLrRadioCode] call _fnc_signal];
        };
    };

    // Wrist launcher, while wearing the ARC vest: labelled with the round in it (RKT, GRP), READY or EMPTY, the spares
    // of that round carried and the fire key, or the reload key while empty with any round to load. Greyed out while
    // empty
    if ([_unit] call solar_60th_fnc_hasWristRocket) then {
        private _loaded = _unit getVariable ["solar_60th_wristRocket_loaded", false];
        private _round = _unit getVariable ["solar_60th_wristRocket_round", "solar_60th_WristRocket_Ammo"];
        private _items = items _unit;
        private _spare = {_x == _round} count _items;
        private _value = format [
            "<t font='PuristaBold' color='%1'>%2</t><t font='PuristaMedium' color='%3'>  +%4</t>",
            [_warningHex, _textHex] select _loaded, ["EMPTY", "READY"] select _loaded, _headerHex, _spare
        ];
        private _canLoad = !_loaded && {(call solar_60th_fnc_wristRocketRounds) findIf {_x in _items} >= 0};
        private _action = ["solar_60th_wristRocket_fire", "solar_60th_wristRocket_reload"] select _canLoad;
        private _key = ["60th Solar Detachment", _action] call solar_60th_fnc_uiKeyName;
        if (_key != "") then {
            _value = _value + format ["<t font='PuristaMedium' color='%1'>  [%2]</t>", _accent call _fnc_hex, toUpper _key];
        };
        _rows pushBack ["wristRocket", getText (configFile >> "CfgWeapons" >> _round >> "solar_60th_wristRocket_hudName"), -1, _value, !_loaded, ""];
    };

    {
        switch (toLower _x) do {
            // Set on the Squad Lead Panel: [condition, set by, time], green until someone sets it
            case "airborne": {
                private _condition = (missionNamespace getVariable ["solar_60th_airborne_condition", [0]]) select 0;
                _rows pushBack ["airborne", "AIRBORNE", (round _condition max 0) min 3, "", false, ""];
            };
        };
    } forEach getArray (configFile >> "CfgWeapons" >> headgear _unit >> "solar_60th_hud_notify");
    _rows = _rows select [0, count (_controls get "notifyLabels")];

    // When each row last changed. The first look doesn't count as a change
    {
        _x params ["_key", "", "_status", "_value"];
        private _seen = solar_60th_hud_notifySeen getOrDefault [_key, [[_status, _value], -1e9]];
        if ((_seen select 0) isNotEqualTo [_status, _value]) then {_seen = [[_status, _value], diag_tickTime]};
        solar_60th_hud_notifySeen set [_key, _seen];
        _x pushBack (diag_tickTime - (_seen select 1) < 10);
    } forEach _rows;

    // Still at its default spot (the layout editor saves every element once it's been opened, moved or not): sit on
    // the radar. Moved: its top left at the editor position
    ("solar_60th_hud_notify_grid" call solar_60th_fnc_hudLayout) params ["_posX", "_posY"];
    private _default = solar_60th_hud_layoutDefaults get "solar_60th_hud_notify_grid";
    private _moved = abs (_posX - (_default select 0)) > 0.001 || {abs (_posY - (_default select 1)) > 0.001};
    private _onRadar = _radarPos isNotEqualTo [] && {!_moved};
    private _w = _stripW + 2 * _pad + 0.11 * safeZoneW * _s;
    if (_onRadar) then {
        _posX = _radarPos select 0;
        _w = _radarPos select 2;
    };
    _posX = _posX min (safeZoneX + safeZoneW - _w - _screenMargin);
    private _innerW = _w - _stripW - 2 * _pad;

    private _cellW = 0.011 * _s;
    private _cellH = _cellW * _aspect * 1.25;
    private _cellGap = 3 * pixelW;
    private _meterW = 4 * _cellW + 3 * _cellGap;
    private _edgeW = 3 * pixelW;
    private _rowPad = 0.003 * _s;
    // Black's own colour doesn't show on the panel: charcoal fill, white outline
    private _charcoal = [0.17, 0.17, 0.17];
    private _white = [0.95, 0.95, 0.95];

    // Lays the panel out with its top left at a point, returns its height
    private _fnc_layout = {
        params ["_left", "_top"];
        private _innerX = _left + _stripW + _pad;
        private _y = _top + _pad;

        // Header: NTF-SYS tab, then the title
        ["notify", _innerX, _y, "NTF-SYS"] call _fnc_tab;
        private _titleCtrl = _controls get "notifyTitle";
        private _titleX = _innerX + _tabW + _gap;
        private _titleW = _innerW - _tabW - _gap;
        private _titleH = [
            _titleCtrl, format ["<t size='%1' font='PuristaMedium' color='%2'>STATUS</t>", _s * 0.85, _headerHex], _titleX, _y, _titleW
        ] call _fnc_setText;
        private _rowH = _titleH max _tabH;
        _titleCtrl ctrlSetPosition [_titleX, _y + (_rowH - _titleH) / 2, _titleW, _titleH];
        _titleCtrl ctrlCommit 0;
        _y = _y + _rowH + _gap;

        private _bands = _controls get "notifyBands";
        private _edges = _controls get "notifyEdges";
        private _labels = _controls get "notifyLabels";
        private _values = _controls get "notifyValues";
        private _glows = _controls get "notifyGlows";
        private _borders = _controls get "notifyBorders";
        private _fills = _controls get "notifyFills";
        {
            _x params ["_key", "_label", "_status", "_value", "_off", "_signal", "_changed"];
            private _row = _forEachIndex;
            private _readout = _status < 0;
            private _black = _status == 3;
            // On air: TX and RX in their own colours (addon options)
            private _live = _signal != "";
            private _signalColor = [solar_60th_hud_colorRX, solar_60th_hud_colorTX] select ((_signal select [0, 2]) == "TX");
            private _signalHex = _signalColor call _fnc_hex;
            private _color = switch (true) do {
                case (_live): {_signalColor select [0, 3]};
                case (_off): {[0.5, 0.5, 0.5]};
                case (_readout): {_accent select [0, 3]};
                case (_black): {_white};
                default {_status call solar_60th_fnc_hudStatusColor};
            };

            // Label, clear of the edge stripe and the meter (or the readout, which takes the rest of the row)
            private _labelCtrl = _labels select _row;
            private _labelX = _innerX + _edgeW + 1.5 * _gap;
            private _labelW = [_innerW - (_labelX - _innerX) - _meterW - 2 * _gap, 0.05 * _s] select _readout;
            private _labelH = [
                _labelCtrl, format [
                    "<t size='%1' font='PuristaBold' color='%2'>%3</t>", _s * 0.75, [_textHex, _signalHex] select _live, _label
                ], _labelX, _y, _labelW
            ] call _fnc_setText;

            // Readout: the value right aligned where the meter would be, the signal tag in front of it while on air
            private _valueCtrl = _values select _row;
            private _valueX = _labelX + _labelW + _gap;
            private _valueW = _innerX + _innerW - _valueX - 3 * pixelW;
            private _valueH = 0;
            if (_readout) then {
                private _signalTag = "";
                if (_live) then {
                    _signalTag = format ["<t font='PuristaBold' color='%1'>%2  </t>", [_textHex, _signalHex] select _pulse, _signal];
                };
                _valueH = [
                    _valueCtrl, format ["<t size='%1' align='right'>%2%3</t>", _s * 0.7, _signalTag, _value], _valueX, _y, _valueW
                ] call _fnc_setText;
            };

            private _lineH = (_labelH max _valueH max (_cellH + 4 * pixelH)) + 2 * _rowPad;
            _labelCtrl ctrlSetPosition [_labelX, _y + (_lineH - _labelH) / 2, _labelW, _labelH];
            _labelCtrl ctrlCommit 0;

            // Row tint and edge stripe in the row's colour. Flashes after a change, pulses strong while on air
            private _tint = [0.08, [0.12, 0.35] select _pulse] select _changed;
            if (_live) then {_tint = [0.22, 0.4] select _pulse};
            if (_black || _off) then {_tint = _tint * 0.6};
            [_bands select _row, _color + [_tint], [_innerX, _y, _innerW, _lineH]] call _fnc_setBox;
            [_edges select _row, _color + [1], [_innerX, _y, _edgeW, _lineH]] call _fnc_setBox;

            if (_readout) then {
                _valueCtrl ctrlSetPosition [_valueX, _y + (_lineH - _valueH) / 2, _valueW, _valueH];
                _valueCtrl ctrlCommit 0;
                (_glows select _row) ctrlShow false;
                {_x ctrlShow false} forEach ((_borders select [_row * 4, 4]) + (_fills select [_row * 4, 4]));
            } else {
                _valueCtrl ctrlShow false;

                // Meter: one cell per state. The one in effect is solid, outlined and glows; the rest are dim
                private _meterX = _innerX + _innerW - _meterW - 3 * pixelW;
                private _cellY = _y + (_lineH - _cellH) / 2;
                for "_cell" from 0 to 3 do {
                    private _index = _row * 4 + _cell;
                    private _cellX = _meterX + _cell * (_cellW + _cellGap);
                    private _cellColor = _cell call solar_60th_fnc_hudStatusColor;
                    if (_cell == _status) then {
                        private _fill = [_cellColor, _charcoal] select _black;
                        private _outline = [_cellColor apply {_x + (1 - _x) * 0.5}, _white] select _black;
                        private _glowAlpha = [0.3, [0.3, 0.6] select _pulse] select _changed;
                        [_glows select _row, _outline + [_glowAlpha], [_cellX - 5 * pixelW, _cellY - 5 * pixelH, _cellW + 10 * pixelW, _cellH + 10 * pixelH]] call _fnc_setBox;
                        [_borders select _index, _outline + [1], [_cellX - 2 * pixelW, _cellY - 2 * pixelH, _cellW + 4 * pixelW, _cellH + 4 * pixelH]] call _fnc_setBox;
                        [_fills select _index, _fill + [1], [_cellX, _cellY, _cellW, _cellH]] call _fnc_setBox;
                    } else {
                        [_borders select _index, [1, 1, 1, 0.12], [_cellX - pixelW, _cellY - pixelH, _cellW + 2 * pixelW, _cellH + 2 * pixelH]] call _fnc_setBox;
                        [_fills select _index, [_cellColor + [0.25], [0.4, 0.4, 0.4, 0.35]] select (_cell == 3), [_cellX, _cellY, _cellW, _cellH]] call _fnc_setBox;
                    };
                };
            };
            _y = _y + _lineH + _gap;
        } forEach _rows;

        // Rows not in use
        for "_row" from count _rows to count _labels - 1 do {
            {_x ctrlShow false} forEach [_bands select _row, _edges select _row, _labels select _row, _values select _row, _glows select _row];
            {_x ctrlShow false} forEach ((_borders select [_row * 4, 4]) + (_fills select [_row * 4, 4]));
        };

        _y = _y + (["notify", _innerX, _y, _innerW, "STATUS"] call _fnc_footer);
        _y + _pad - _top
    };

    // Nothing to show without TFAR or the ARC vest, on a helmet with no solar_60th_hud_notify[]
    if (_rows isEqualTo []) then {
        "notify" call _fnc_hide;
    } else {
        private _h = [_posX, _posY] call _fnc_layout;
        if (_onRadar) then {
            _posY = (_radarPos select 1) - _gap - _h;
            [_posX, _posY] call _fnc_layout;
        };
        ["notify", _posX, _posY, _w, _h] call _fnc_frame;
    };
} else {
    "notify" call _fnc_hide;
};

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

// Camera feed, bottom right by default. Position and width from the layout editor
if (!isNull _camTarget) then {
    ("solar_60th_hud_cam_grid" call solar_60th_fnc_hudLayout) params ["_camX", "_camY", "_camW"];
    // Keep the whole panel on screen. Its height depends on the width and the text, so last frame's height is used
    _camW = _camW min safeZoneW;
    _camX = (_camX min (safeZoneX + safeZoneW - _camW)) max safeZoneX;
    _camY = (_camY min (safeZoneY + safeZoneH - (missionNamespace getVariable ["solar_60th_hud_camH", 0]))) max safeZoneY;
    private _innerX = _camX + _stripW + _pad;
    private _innerW = _camW - _stripW - 2 * _pad;
    private _feedH = (_innerW / 2) * _aspect; // the feed renders at 2:1
    private _status = solar_60th_hud_camStatus;

    private _titleText = format [
        "<t size='%1' font='PuristaSemibold' color='%2'>%3</t><t size='%4' align='right' font='PuristaMedium' color='%5'>%6</t>",
        _s * 0.8, _textHex, toUpper ((name _camTarget) call _fnc_escape), _s * 0.7, _headerHex,
        [format ["%1M", round (_unit distance _camTarget)], "OFFLINE"] select (_status != "")
    ];
    // Header: HLM-CAM tab, the live dot, then their name and distance, with the feed underneath
    private _dotH = 0.008 * _s;
    private _dotW = _dotH / _aspect;
    private _titleX = _innerX + _tabW + _gap + _dotW + _gap;
    private _titleW = _innerW - (_titleX - _innerX);
    private _titleCtrl = _controls get "camTitle";
    private _titleH = [_titleCtrl, _titleText, _titleX, 0, _titleW] call _fnc_setText;
    private _rowH = _titleH max _tabH;
    private _h = _pad + _rowH + _gap + _feedH + _pad;
    private _top = _camY;

    ["cam", _innerX, _top + _pad, "HLM-CAM"] call _fnc_tab;
    _titleCtrl ctrlSetPosition [_titleX, _top + _pad + (_rowH - _titleH) / 2, _titleW, _titleH];
    _titleCtrl ctrlCommit 0;
    [_controls get "camDot", [[1, 0.2, 0.2], [0.25, 1] select (_pulse && {_status == ""})] call _fnc_rgba, [_innerX + _tabW + _gap, _top + _pad + (_rowH - _dotH) / 2, _dotW, _dotH]] call _fnc_setBox;

    private _feedY = _top + _pad + _rowH + _gap;
    private _feed = _controls get "camFeed";
    _feed ctrlSetPosition [_innerX, _feedY, _innerW, _feedH];
    _feed ctrlCommit 0;
    _feed ctrlShow (_status == "");

    private _statusCtrl = _controls get "camStatus";
    if (_status == "") then {
        _statusCtrl ctrlShow false;
    } else {
        _statusCtrl ctrlSetStructuredText parseText format [
            "<t size='%1' align='center' font='PuristaBold' color='%2'>%3</t>", _s * 0.9, _warningHex, _status
        ];
        _statusCtrl ctrlSetPosition [_innerX, _feedY + _feedH / 2 - 0.025 * _s, _innerW, 0.05 * _s];
        _statusCtrl ctrlCommit 0;
        _statusCtrl ctrlShow true;
    };

    private _footerH = ["cam", _innerX, _feedY + _feedH + _gap, _innerW, "HELMET CAM"] call _fnc_footer;
    _h = _h + _footerH + _gap;
    ["cam", _camX, _top, _camW, _h] call _fnc_frame;
    solar_60th_hud_camH = _h;
} else {
    "cam" call _fnc_hide;
};

solar_60th_hud_frame = _frame;
