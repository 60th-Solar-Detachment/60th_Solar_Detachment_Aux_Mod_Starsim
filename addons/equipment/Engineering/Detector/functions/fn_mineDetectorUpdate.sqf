/*
 * Shows, hides and refreshes the Mine Detector HUD. Called 20 times a second by the loop in fn_mineDetectorInit.
 *
 * Clone helmet style, like the 60th HUD: accent corner brackets, a rule along the top and a header tab.
 *
 * Header:  [MIN-DET] <live dot> SWEEPING ............... <n> IN CONE
 *          Turns red with DANGER CLOSE when a contact is inside the danger close distance, frame and all
 * Scope:   top-down view, forward up, you near the bottom. Range marks, the cone edges and a sweep line.
 *          Contacts in the cone are bright, remembered ones fade out over the contact memory time
 * Meter:   signal strength of the nearest contact in the cone, 16 segments
 * Readout: CONTACT <distance> <clock direction> ........ <type>
 *          <n> MARKED  //  RANGE <m>  //  CONE <deg>  //  [key] OFF
 *
 * Detection: anything solar_60th_fnc_mineDetectorScan finds within range, inside the cone of where you're looking.
 */
private _unit = call CBA_fnc_currentUnit;
private _layer = "solar_60th_mineDetector";
private _display = uiNamespace getVariable ["solar_60th_mineDetector_display", displayNull];

// Rescan twice a second, and turn off if the player can no longer use it (dropped the detector, switched unit...)
if (solar_60th_mineDetector_active && {diag_tickTime >= solar_60th_mineDetector_nextScan}) then {
    solar_60th_mineDetector_nextScan = diag_tickTime + 0.5;
    ([_unit] call solar_60th_fnc_mineDetectorCanUse) params ["_canUse", "_reason"];
    if (!alive _unit || {!_canUse}) then {
        solar_60th_mineDetector_active = false;
        if (alive _unit) then {
            [["MINE DETECTOR", 1.2, (solar_60th_mineDetector_colorAccent select [0, 3]) + [1]], [_reason]] call CBA_fnc_notify;
        };
    } else {
        solar_60th_mineDetector_candidates = [_unit] call solar_60th_fnc_mineDetectorScan;
    };
};

private _show = solar_60th_mineDetector_active
    && {alive _unit}
    && {isNull curatorCamera}
    && {!visibleMap};

if (!_show) exitWith {
    if (!solar_60th_mineDetector_active) then {
        solar_60th_mineDetector_contacts = createHashMap;
        solar_60th_mineDetector_candidates = [];
    };
    if (!isNull _display) then {
        _layer cutText ["", "PLAIN"];
        uiNamespace setVariable ["solar_60th_mineDetector_display", displayNull];
    };
};

if (isNull _display) then {
    _layer cutRsc ["solar_60th_RscMineDetector", "PLAIN", -1, false];
    _display = uiNamespace getVariable ["solar_60th_mineDetector_display", displayNull];
};
if (isNull _display) exitWith {};

private _controls = _display getVariable ["solar_60th_mineDetector_controls", createHashMap];
if (count _controls == 0) then {
    _controls = [_display] call solar_60th_fnc_mineDetectorCreate;
};

// Detection
private _range = solar_60th_mineDetector_range;
private _cone = solar_60th_mineDetector_cone;
private _memory = solar_60th_mineDetector_memory;
private _dangerClose = solar_60th_mineDetector_dangerClose;
private _look = getCameraViewDirection _unit;
private _heading = (_look select 0) atan2 (_look select 1);
private _origin = getPosASLVisual _unit;
private _now = diag_tickTime;

// Remembered contacts: hashValue of the object -> [object, last time it was in the cone]
private _known = solar_60th_mineDetector_contacts;
{
    if (!isNull _x) then {
        private _offset = (getPosASLVisual _x) vectorDiff _origin;
        private _relative = ((((_offset select 0) atan2 (_offset select 1)) - _heading) + 540) mod 360 - 180;
        if ((_cone >= 360 || {abs _relative <= _cone / 2}) && {(_x distance _unit) <= _range}) then {
            _known set [hashValue _x, [_x, _now]];
        };
    };
} forEach solar_60th_mineDetector_candidates;

// Contacts: [object, distance, bearing relative to where you look, in the cone now, seconds since last in the cone]
private _contacts = [];
{
    _y params ["_object", "_seen"];
    private _age = _now - _seen;
    if (isNull _object || {_age > (_memory max 0.1)}) then {
        _known deleteAt _x;
    } else {
        private _offset = (getPosASLVisual _object) vectorDiff _origin;
        private _relative = ((((_offset select 0) atan2 (_offset select 1)) - _heading) + 540) mod 360 - 180;
        _contacts pushBack [_object, _unit distance _object, _relative, _age < 0.1, _age];
    };
} forEach +_known;

private _live = _contacts select {_x select 3};
private _nearest = [];
if (_live isNotEqualTo []) then {
    private _keyed = [];
    {_keyed pushBack [_x select 1, _forEachIndex]} forEach _live;
    _keyed sort true;
    _nearest = _live select ((_keyed select 0) select 1);
};
private _danger = _nearest isNotEqualTo [] && {(_nearest select 1) <= _dangerClose};

// Colours from the addon options
private _fnc_hex = {(_this select [0, 3]) call BIS_fnc_colorRGBtoHTML};
private _fnc_rgba = {params ["_color", "_alpha"]; (_color select [0, 3]) + [_alpha]};
private _accent = solar_60th_mineDetector_colorAccent;
private _header = solar_60th_mineDetector_colorHeader;
private _contactColor = solar_60th_mineDetector_colorContact;
private _dangerColor = solar_60th_mineDetector_colorDanger;
private _headerHex = _header call _fnc_hex;

// Layout
private _s = solar_60th_mineDetector_textSize;
private _pulse = (floor (_now * 4)) mod 2 == 0; // flips four times a second
// Position and width from the layout editor (Options > Game > Layout)
("solar_60th_mineDetector_grid" call solar_60th_fnc_hudLayout) params ["_posX", "_posY", "_w"];
private _accentW = 0.0035; // inset from the panel's left edge, clear of the corner brackets
private _padX = 0.006 * _s;
private _padY = 0.006 * _s;
private _gap = 0.004 * _s;
private _innerX = _posX + _accentW + _padX;
private _innerW = _w - _accentW - 2 * _padX;
private _aspect = pixelH / pixelW; // x units to y units for the same number of pixels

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

// Frame colour: accent, red while danger close
private _frameColor = [_accent, _dangerColor] select _danger;

// Header: MIN-DET tab, live dot, state ........ <n> IN CONE
private _band = _controls get "band";
private _dot = _controls get "dot";
private _title = _controls get "title";
private _y = _posY;
private _tabW = 0.075 * _s;
private _tabH = 0.026 * _s;
private _dotH = 0.009 * _s;
private _dotW = _dotH / _aspect;
private _titleLeft = _innerX + _tabW + _padX + _dotW + _padX;
private _stateText = [["SWEEPING", "CONTACT"] select (_live isNotEqualTo []), "DANGER CLOSE"] select _danger;
private _stateHex = [[_headerHex, _contactColor call _fnc_hex] select (_live isNotEqualTo []), _dangerColor call _fnc_hex] select _danger;
private _headerText = format ["<t size='%1' font='PuristaBold' color='%2'>%3</t>", _s * 1.05, _stateHex, _stateText];
_headerText = _headerText + format [
    "<t size='%1' align='right' font='PuristaBold' color='%2'>%3 IN CONE</t>",
    _s * 0.9, [_headerHex, _contactColor call _fnc_hex] select (_live isNotEqualTo []), count _live
];
private _titleW = _innerX + _innerW - _titleLeft;
private _headerH = [_title, _headerText, _titleLeft, _y + _padY, _titleW] call _fnc_setText;
private _rowH = _headerH max _tabH;
_title ctrlSetPosition [_titleLeft, _y + _padY + (_rowH - _headerH) / 2, _titleW, _headerH];
_title ctrlCommit 0;
private _bandH = _rowH + 2 * _padY;
// Band: faint, flashes red while danger close
private _bandColor = [[_accent, 0.08] call _fnc_rgba, [_dangerColor, [0.2, 0.45] select _pulse] call _fnc_rgba] select _danger;
[_band, _bandColor, [_posX, _y, _w, _bandH]] call _fnc_setBox;
[_controls get "tab", [_frameColor, 0.9] call _fnc_rgba, [_innerX, _y + _padY, _tabW, _tabH]] call _fnc_setBox;
private _tabText = _controls get "tabText";
private _tabTextH = [_tabText, format ["<t size='%1' align='center' font='PuristaBold' color='#141414'>MIN-DET</t>", _s * 0.85], _innerX, _y + _padY, _tabW] call _fnc_setText;
_tabText ctrlSetPosition [_innerX, _y + _padY + (_tabH - _tabTextH) / 2, _tabW, _tabTextH];
_tabText ctrlCommit 0;
[_dot, [_frameColor, [0.25, 1] select _pulse] call _fnc_rgba, [_innerX + _tabW + _padX, _y + (_bandH - _dotH) / 2, _dotW, _dotH]] call _fnc_setBox;
_y = _y + _bandH + _gap;

// Scope: you sit 70% of the way down, forward range above, 40% of range behind.
// Metres to screen: _sx across, _sy up and down, the same number of pixels each way
private _sx = (_innerW / 2) / _range;
private _sy = _sx * _aspect;
private _scopeTop = _y;
private _scopeH = 1.4 * _range * _sy;
private _ox = _innerX + _innerW / 2;
private _oy = _scopeTop + _range * _sy;
[_controls get "scope", [0, 0, 0, 0.35], [_innerX, _scopeTop, _innerW, _scopeH]] call _fnc_setBox;

{
    private _fraction = (_forEachIndex + 1) / 4;
    private _lineY = _oy - _fraction * _range * _sy;
    [_x, [_accent, [0.12, 0.3] select (_forEachIndex == 3)] call _fnc_rgba, [_innerX, _lineY, _innerW, pixelH]] call _fnc_setBox;
    [
        (_controls get "rangeLabels") select _forEachIndex,
        format ["<t size='%1' font='PuristaMedium' color='%2'>%3M</t>", _s * 0.6, _headerHex, round (_fraction * _range)],
        _innerX + pixelW * 2, _lineY, _innerW / 3
    ] call _fnc_setText;
} forEach (_controls get "rangeLines");
[_controls get "axisV", [_accent, 0.12] call _fnc_rgba, [_ox, _scopeTop, pixelW, _scopeH]] call _fnc_setBox;
[_controls get "axisH", [_accent, 0.12] call _fnc_rgba, [_innerX, _oy, _innerW, pixelH]] call _fnc_setBox;

// Cone edges: thin pictures centred halfway along each edge, rotated to it. Hidden for a full circle
{
    if (_cone >= 360) then {
        _x ctrlShow false;
    } else {
        private _angle = [-1, 1] select _forEachIndex;
        _angle = _angle * _cone / 2;
        private _length = _range * _sy;
        private _midX = _ox + (_range / 2) * (sin _angle) * _sx;
        private _midY = _oy - (_range / 2) * (cos _angle) * _sy;
        private _lineW = 2 * pixelW;
        _x ctrlSetTextColor ([_accent, 0.5] call _fnc_rgba);
        _x ctrlSetPosition [_midX - _lineW / 2, _midY - _length / 2, _lineW, _length];
        _x ctrlSetAngle [_angle, 0.5, 0.5];
        _x ctrlCommit 0;
        _x ctrlShow true;
    };
} forEach (_controls get "cone");

// Sweep: a line that climbs from you to full range every 1.2 seconds, fading as it goes
private _sweep = _controls get "sweep";
if (ctrlCommitted _sweep) then {
    _sweep ctrlSetBackgroundColor ([_accent, 0.8] call _fnc_rgba);
    _sweep ctrlSetPosition [_innerX, _oy, _innerW, 2 * pixelH];
    _sweep ctrlSetFade 0;
    _sweep ctrlCommit 0;
    _sweep ctrlSetPosition [_innerX, _oy - _range * _sy, _innerW, 2 * pixelH];
    _sweep ctrlSetFade 0.85;
    _sweep ctrlCommit 1.2;
};
_sweep ctrlShow true;

// Blips
private _blipPx = 5 * _s;
{
    private _contact = _contacts param [_forEachIndex, []];
    private _shown = false;
    if (_contact isNotEqualTo []) then {
        _contact params ["", "_distance", "_relative", "_inCone", "_age"];
        private _across = _distance * sin _relative;
        private _ahead = _distance * cos _relative;
        if (abs _across <= _range && {_ahead <= _range} && {_ahead >= -0.4 * _range}) then {
            private _isDanger = _distance <= _dangerClose;
            private _color = [_contactColor, _dangerColor] select _isDanger;
            private _alpha = [0.25 + 0.5 * (1 - _age / (_memory max 1)), [1, [0.35, 1] select _pulse] select _isDanger] select _inCone;
            private _size = [_blipPx * 0.7, _blipPx] select _inCone;
            [
                _x, [_color, _alpha] call _fnc_rgba,
                [_ox + _across * _sx - _size * pixelW / 2, _oy - _ahead * _sy - _size * pixelH / 2, _size * pixelW, _size * pixelH]
            ] call _fnc_setBox;
            _shown = true;
        };
    };
    if (!_shown) then {_x ctrlShow false};
} forEach (_controls get "blips");

private _youPx = 4 * _s;
[_controls get "you", [_header, 1] call _fnc_rgba, [_ox - _youPx * pixelW / 2, _oy - _youPx * pixelH / 2, _youPx * pixelW, _youPx * pixelH]] call _fnc_setBox;
_y = _scopeTop + _scopeH + _gap;

// Signal meter: strength of the nearest contact in the cone
private _strength = if (_nearest isEqualTo []) then {0} else {1 - (((_nearest select 1) / _range) min 1)};
private _meter = _controls get "meter";
private _segments = count _meter;
private _segmentGap = pixelW * 2;
private _segmentW = (_innerW - (_segments - 1) * _segmentGap) / _segments;
private _segmentH = 6 * _s * pixelH;
private _lit = ceil (_strength * _segments);
{
    private _fraction = _forEachIndex / _segments;
    private _color = if (_forEachIndex < _lit) then {
        [[[_accent, _contactColor] select (_fraction >= 0.55), _dangerColor] select (_fraction >= 0.8), 1] call _fnc_rgba
    } else {
        [1, 1, 1, 0.08]
    };
    [_x, _color, [_innerX + _forEachIndex * (_segmentW + _segmentGap), _y, _segmentW, _segmentH]] call _fnc_setBox;
} forEach _meter;
_y = _y + _segmentH + _gap;

// Readout
private _lines = [];
if (_nearest isEqualTo []) then {
    _lines pushBack format [
        "<t size='%1' font='PuristaBold' color='%2'>NO CONTACT</t><t size='%3' align='right' font='PuristaMedium' color='%2'>SWEEP THE GROUND AHEAD</t>",
        _s, _headerHex, _s * 0.7
    ];
} else {
    _nearest params ["_object", "_distance", "_relative"];
    private _clock = (round (((_relative + 360) mod 360) / 30)) mod 12;
    if (_clock == 0) then {_clock = 12};
    private _type = "UNKNOWN CONTACT";
    if (solar_60th_mineDetector_identify) then {
        private _names = missionNamespace getVariable ["solar_60th_mineDetector_names", createHashMap];
        private _class = typeOf _object;
        _type = _names getOrDefault [_class, ""];
        if (_type == "") then {
            // Mines are ammo, their name lives on the magazine that places them
            private _magazines = format ["getText (_x >> 'ammo') == '%1'", _class] configClasses (configFile >> "CfgMagazines");
            _type = if (_magazines isNotEqualTo []) then {getText ((_magazines select 0) >> "displayName")} else {getText (configOf _object >> "displayName")};
            if (_type == "") then {_type = "Unknown contact"};
            _names set [_class, _type];
            solar_60th_mineDetector_names = _names;
        };
        _type = toUpper _type;
    };
    private _color = [_contactColor, _dangerColor] select _danger;
    _lines pushBack format [
        "<t size='%1' font='PuristaBold' color='%2'>CONTACT  </t><t size='%1' font='PuristaBold' color='#dddddd'>%3M</t><t size='%4' font='PuristaMedium' color='%5'>   %6 O'CLOCK</t><t size='%4' align='right' font='PuristaBold' color='%2'>%7</t>",
        _s, _color call _fnc_hex, (round (_distance * 10)) / 10, _s * 0.75, _headerHex, _clock,
        (_type regexReplace ["&", "&amp;"]) regexReplace ["<", "&lt;"]
    ];
};

private _status = [
    format ["%1 MARKED", count _contacts],
    format ["RANGE %1M", round _range],
    ["CONE " + str round _cone, "CONE 360"] select (_cone >= 360)
];
private _keybind = ["60th Solar Detachment", "solar_60th_mineDetector_toggle"] call CBA_fnc_getKeybind;
if (!isNil "_keybind") then {
    (_keybind select 5) params [["_key", -1], ["_modifiers", [false, false, false]]];
    if (_key > 0) then {_status pushBack format ["[%1] OFF", [_key, _modifiers] call CBA_fnc_localizeKey]};
};
_lines pushBack format ["<t size='%1' font='PuristaMedium' color='%2'>%3</t>", _s * 0.65, _headerHex, _status joinString "   //   "];
_y = _y + ([_controls get "readout", _lines joinString "<br/>", _innerX, _y, _innerW] call _fnc_setText);

// Footer strip inside the brackets: unit code on the left, the detector's name in Aurebesh on the right (red while
// danger close)
_y = _y + _gap;
_y = _y + ([
    _controls get "holoAure",
    format [
        "<t size='%1' font='PuristaLight' color='#80%2'>60TH // SD</t><t size='%3' align='right' font='ls_aurebesh' color='#BF%4'>MINE DETECTOR</t>",
        _s * 0.6, _headerHex select [1], _s * 0.75, (_frameColor call _fnc_hex) select [1]
    ],
    _innerX, _y, _innerW
] call _fnc_setText);

// Panel, clone helmet style: background, a faint rule along the top and an L in each corner, red while danger close
private _h = _y - _posY + _padY;
private _background = _display displayCtrl 1;
_background ctrlSetBackgroundColor solar_60th_mineDetector_colorBackground;
_background ctrlSetPosition [_posX, _posY, _w, _h];
_background ctrlCommit 0;

private _rule = _display displayCtrl 2;
_rule ctrlSetBackgroundColor ([_frameColor, 0.45] call _fnc_rgba);
_rule ctrlSetPosition [_posX, _posY, _w, pixelH];
_rule ctrlCommit 0;

private _thickW = 2 * pixelW;
private _thickH = 2 * pixelH;
private _armW = 0.012 * _s;
private _armH = _armW * _aspect;
private _right = _posX + _w;
private _bottom = _posY + _h;
private _bracketColor = [_frameColor, 1] call _fnc_rgba;
private _brackets = _controls get "brackets";
{
    [_brackets select _forEachIndex, _bracketColor, _x] call _fnc_setBox;
} forEach [
    [_posX, _posY, _armW, _thickH], [_posX, _posY, _thickW, _armH],
    [_right - _armW, _posY, _armW, _thickH], [_right - _thickW, _posY, _thickW, _armH],
    [_posX, _bottom - _thickH, _armW, _thickH], [_posX, _bottom - _armH, _thickW, _armH],
    [_right - _armW, _bottom - _thickH, _armW, _thickH], [_right - _thickW, _bottom - _armH, _thickW, _armH]
];

// Holo: a faint scan line sweeping down the panel every 3 seconds (restarted when the last sweep finishes), red while
// danger close
private _scan = _controls get "holoScan";
if (ctrlCommitted _scan) then {
    _scan ctrlSetBackgroundColor ([_frameColor, 0.22] call _fnc_rgba);
    _scan ctrlSetPosition [_posX, _posY, _w, 2 * pixelH];
    _scan ctrlSetFade 0;
    _scan ctrlCommit 0;
    _scan ctrlSetPosition [_posX, _bottom - 2 * pixelH, _w, 2 * pixelH];
    _scan ctrlSetFade 1;
    _scan ctrlCommit 3;
};
_scan ctrlShow true;
