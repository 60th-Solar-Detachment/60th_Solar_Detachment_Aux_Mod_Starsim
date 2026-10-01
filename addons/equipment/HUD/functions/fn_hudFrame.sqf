/*
 * Draws the parts of the 60th HUD that move with the view, every frame: the compass tape and the radar blips.
 * Works from what solar_60th_fnc_hudUpdate last handed over in solar_60th_hud_frame (nothing when the HUD is hidden).
 *
 * Compass: 120 degrees of heading tape in corner brackets, ticks every 5 degrees, labels every 15 (N, NE, E... on
 *          the 45s), squad members as fireteam-coloured marks under the tape, your map waypoint with its distance (NAV),
 *          a pointer and the exact heading under the centre mark
 * Radar:   heading dial turned to north, squad members as arrows, heading up, pointing where they face.
 *          Anyone past range sits on the outer ring, dimmed
 */
private _frame = missionNamespace getVariable ["solar_60th_hud_frame", createHashMap];
if (count _frame == 0) exitWith {};
private _display = uiNamespace getVariable ["solar_60th_hud_display", displayNull];
if (isNull _display) exitWith {};
private _controls = _display getVariable ["solar_60th_hud_controls", createHashMap];
if (count _controls == 0) exitWith {};

private _unit = _frame get "unit";
private _squad = _frame get "squad";
private _look = getCameraViewDirection _unit;
private _heading = (((_look select 0) atan2 (_look select 1)) + 360) mod 360;
private _origin = getPosASLVisual _unit;
private _s = solar_60th_hud_scale;
private _accent = solar_60th_hud_colorAccent select [0, 3];
private _warning = solar_60th_hud_colorWarning select [0, 3];
private _pulse = 0.55 + 0.45 * sin (diag_tickTime * 540);
private _fnc_hex = {(_this select [0, 3]) call BIS_fnc_colorRGBtoHTML};
private _fnc_bearing = {
    private _offset = (getPosASLVisual _this) vectorDiff _origin;
    (((_offset select 0) atan2 (_offset select 1)) + 360) mod 360
};
// Degrees from where you look, -180 to 180
private _fnc_relative = {((_this - _heading) + 540) mod 360 - 180};

// Compass
if (_frame get "compass") then {
    private _span = 60;
    // Position and width from the layout editor
    ("solar_60th_hud_compass_grid" call solar_60th_fnc_hudLayout) params ["_left", "_y", "_cw"];
    private _cx = _left + _cw / 2;
    private _th = 0.044 * safeZoneH * _s;
    private _fnc_x = {_cx + (_this / _span) * (_cw / 2)};
    private _fnc_fade = {((abs _this) / _span) ^ 2};

    private _bg = _controls get "compassBg";
    _bg ctrlSetBackgroundColor solar_60th_hud_colorBackground;
    _bg ctrlSetPosition [_left, _y, _cw, _th];
    _bg ctrlCommit 0;
    _bg ctrlShow true;
    private _line = _controls get "compassLine";
    _line ctrlSetBackgroundColor (_accent + [0.8]);
    _line ctrlSetPosition [_left, _y + _th - pixelH, _cw, pixelH];
    _line ctrlCommit 0;
    _line ctrlShow true;

    // Accent L in each corner, like the panels
    private _armW = 0.012 * _s;
    private _armH = _armW * (pixelH / pixelW);
    private _right = _left + _cw;
    private _bottom = _y + _th;
    {
        private _bracket = (_controls get "compassBrackets") select _forEachIndex;
        _bracket ctrlSetBackgroundColor (_accent + [1]);
        _bracket ctrlSetPosition _x;
        _bracket ctrlCommit 0;
        _bracket ctrlShow true;
    } forEach [
        [_left, _y, _armW, 2 * pixelH], [_left, _y, 2 * pixelW, _armH],
        [_right - _armW, _y, _armW, 2 * pixelH], [_right - 2 * pixelW, _y, 2 * pixelW, _armH],
        [_left, _bottom - 2 * pixelH, _armW, 2 * pixelH], [_left, _bottom - _armH, 2 * pixelW, _armH],
        [_right - _armW, _bottom - 2 * pixelH, _armW, 2 * pixelH], [_right - 2 * pixelW, _bottom - _armH, 2 * pixelW, _armH]
    ];

    // Ticks and labels, walking from the left edge in 5 degree steps
    private _ticks = _controls get "compassTicks";
    private _labels = _controls get "compassLabels";
    private _tickIndex = 0;
    private _labelIndex = 0;
    private _labelW = 0.065 * _s;
    private _deg = (ceil ((_heading - _span) / 5)) * 5;
    while {_deg <= _heading + _span} do {
        private _offset = _deg - _heading;
        private _tickX = _offset call _fnc_x;
        private _fade = _offset call _fnc_fade;
        private _wrapped = ((round _deg) + 360) mod 360;
        private _major = _wrapped mod 15 == 0;

        if (_tickIndex < count _ticks) then {
            private _tick = _ticks select _tickIndex;
            private _tickH = _th * ([0.18, 0.34] select _major);
            private _tickW = pixelW * ([1, 2] select _major);
            _tick ctrlSetBackgroundColor (_accent + [0.9 * (1 - _fade)]);
            _tick ctrlSetPosition [_tickX - _tickW / 2, _y + _th - pixelH - _tickH, _tickW, _tickH];
            _tick ctrlCommit 0;
            _tick ctrlShow true;
            _tickIndex = _tickIndex + 1;
        };

        if (_major && {_labelIndex < count _labels}) then {
            private _label = _labels select _labelIndex;
            // Only rebuild the text when this label moves to a new heading
            if ((_label getVariable ["solar_60th_hud_deg", -1]) != _wrapped) then {
                _label setVariable ["solar_60th_hud_deg", _wrapped];
                private _text = if (_wrapped mod 45 == 0) then {
                    format ["<t size='%1' align='center' font='PuristaBold' color='%2'>%3</t>", _s * 0.85, _accent call _fnc_hex, ["N", "NE", "E", "SE", "S", "SW", "W", "NW"] select (_wrapped / 45)]
                } else {
                    format ["<t size='%1' align='center' font='PuristaLight' color='%2'>%3</t>", _s * 0.7, solar_60th_hud_colorHeader call _fnc_hex, [_wrapped, 3] call CBA_fnc_formatNumber]
                };
                _label ctrlSetStructuredText parseText _text;
            };
            _label ctrlSetPosition [_tickX - _labelW / 2, _y + pixelH, _labelW, _th * 0.6];
            _label ctrlSetFade _fade;
            _label ctrlCommit 0;
            _label ctrlShow true;
            _labelIndex = _labelIndex + 1;
        };
        _deg = _deg + 5;
    };
    for "_i" from _tickIndex to (count _ticks - 1) do {(_ticks select _i) ctrlShow false};
    for "_i" from _labelIndex to (count _labels - 1) do {(_labels select _i) ctrlShow false};

    // Squad members under the tape
    private _marks = _controls get "compassMembers";
    private _markIndex = 0;
    private _markH = 4 * _s * pixelH;
    private _markW = 4 * _s * pixelW;
    {
        _x params ["_member", "_color", "_isDown"];
        if (_member != _unit && {_markIndex < count _marks} && {(_member distance _unit) < 1000}) then {
            private _offset = (_member call _fnc_bearing) call _fnc_relative;
            if (abs _offset <= _span) then {
                private _mark = _marks select _markIndex;
                private _markColor = [_color + [1 - 0.6 * (_offset call _fnc_fade)], _warning + [_pulse]] select _isDown;
                _mark ctrlSetBackgroundColor _markColor;
                _mark ctrlSetPosition [(_offset call _fnc_x) - _markW / 2, _y + _th + pixelH * 2, _markW, _markH];
                _mark ctrlCommit 0;
                _mark ctrlShow true;
                _markIndex = _markIndex + 1;
            };
        };
    } forEach _squad;
    for "_i" from _markIndex to (count _marks - 1) do {(_marks select _i) ctrlShow false};

    // Map waypoint (shift-click on the map). Pinned to the edge when it's outside the tape
    private _wp = _controls get "compassWp";
    private _wpLabel = _controls get "compassWpLabel";
    private _wpPos = customWaypointPosition;
    if (_wpPos isEqualTo []) then {
        _wp ctrlShow false;
        _wpLabel ctrlShow false;
    } else {
        private _wpOffset = (((((_wpPos select 0) - (_origin select 0)) atan2 ((_wpPos select 1) - (_origin select 1))) + 360) mod 360) call _fnc_relative;
        private _clamped = (_wpOffset max -_span) min _span;
        private _wpX = _clamped call _fnc_x;
        private _wpH = 7 * _s * pixelH;
        private _wpW = 7 * _s * pixelW;
        _wp ctrlSetBackgroundColor (([[1, 1, 1], _accent] select (abs _wpOffset <= _span)) + [1]);
        _wp ctrlSetPosition [_wpX - _wpW / 2, _y + _th / 2 - _wpH / 2, _wpW, _wpH];
        _wp ctrlCommit 0;
        _wp ctrlShow true;
        private _wpDistance = _unit distance2D _wpPos;
        _wpLabel ctrlSetStructuredText parseText format [
            "<t size='%1' align='center' font='PuristaBold' color='#ffffff'>NAV %2</t>",
            _s * 0.6, [format ["%1M", round _wpDistance], format ["%1KM", (round (_wpDistance / 100)) / 10]] select (_wpDistance >= 1000)
        ];
        _wpLabel ctrlSetPosition [_wpX - 0.04 * _s, _y + _th + pixelH * 10 * _s, 0.08 * _s, 0.026 * _s];
        _wpLabel ctrlCommit 0;
        _wpLabel ctrlShow true;
    };

    // Centre mark and heading readout
    private _caret = _controls get "compassCaret";
    _caret ctrlSetBackgroundColor (_accent + [1]);
    _caret ctrlSetPosition [_cx - pixelW, _y + _th * 0.45, 2 * pixelW, _th * 0.55 + pixelH * 3];
    _caret ctrlCommit 0;
    _caret ctrlShow true;
    // Pointer: a small triangle pointing down into the tape over the centre mark
    private _pointer = _controls get "compassPointer";
    private _pointerH = _th * 0.3;
    private _pointerW = _pointerH / (pixelH / pixelW);
    _pointer ctrlSetTextColor (_accent + [1]);
    _pointer ctrlSetPosition [_cx - _pointerW / 2, _y + pixelH * 2, _pointerW, _pointerH];
    _pointer ctrlSetAngle [180, 0.5, 0.5];
    _pointer ctrlCommit 0;
    _pointer ctrlShow true;

    private _readoutW = 0.06 * _s;
    private _readoutH = 0.028 * _s;
    private _readoutY = _y + _th + pixelH * 3;
    private _readoutBg = _controls get "compassReadoutBg";
    _readoutBg ctrlSetBackgroundColor (_accent + [0.9]);
    _readoutBg ctrlSetPosition [_cx - _readoutW / 2, _readoutY, _readoutW, _readoutH];
    _readoutBg ctrlCommit 0;
    _readoutBg ctrlShow true;
    private _readout = _controls get "compassReadout";
    private _rounded = (round _heading) mod 360;
    if ((_readout getVariable ["solar_60th_hud_deg", -1]) != _rounded) then {
        _readout setVariable ["solar_60th_hud_deg", _rounded];
        _readout ctrlSetStructuredText parseText format [
            "<t size='%1' align='center' font='PuristaBold' color='#141414'>%2  %3</t>",
            _s * 0.7, [_rounded, 3] call CBA_fnc_formatNumber, ["N", "NE", "E", "SE", "S", "SW", "W", "NW"] select ((round (_heading / 45)) mod 8)
        ];
    };
    _readout ctrlSetPosition [_cx - _readoutW / 2, _readoutY, _readoutW, _readoutH];
    _readout ctrlCommit 0;
    _readout ctrlShow true;
} else {
    {
        private _ctrl = _controls get _x;
        if (_ctrl isEqualType controlNull) then {_ctrl ctrlShow false} else {{_x ctrlShow false} forEach _ctrl};
    } forEach ((keys _controls) select {(_x find "compass") == 0});
};

// Radar blips
private _radar = _frame getOrDefault ["radar", []];
if (_radar isNotEqualTo []) then {
    _radar params ["_ox", "_oy", "_mx", "_my", "_halfW", "_halfH", "_range", "_rs"];

    private _you = _controls get "radarYou";
    private _youH = 14 * _rs * pixelH;
    private _youW = 14 * _rs * pixelW;
    _you ctrlSetTextColor (_accent + [1]);
    _you ctrlSetPosition [_ox - _youW / 2, _oy - _youH / 2, _youW, _youH];
    _you ctrlSetAngle [0, 0.5, 0.5];
    _you ctrlCommit 0;

    // Heading dial: turned so its 0 points north
    private _dial = _controls get "radarDial";
    _dial ctrlSetAngle [(360 - _heading) mod 360, 0.5, 0.5];
    _dial ctrlCommit 0;

    // Sweep: one turn every 4 seconds
    private _sweep = _controls get "radarSweep";
    _sweep ctrlSetAngle [(diag_tickTime * 90) mod 360, 0.5, 0.5];
    _sweep ctrlCommit 0;

    private _blips = _controls get "radarBlips";
    private _blipIndex = 0;
    {
        _x params ["_member", "_color", "_isDown"];
        if (_member != _unit && {_blipIndex < count _blips}) then {
            private _relative = (_member call _fnc_bearing) call _fnc_relative;
            private _distance = _unit distance2D _member;
            private _across = _distance * sin _relative;
            private _ahead = _distance * cos _relative;
            // Past range: slide in along the same line to the dial's outer ring
            private _over = _distance / _range;
            private _edge = _over > 1;
            if (_edge) then {
                _across = _across / _over;
                _ahead = _ahead / _over;
            };
            private _size = [12, 9] select _edge;
            private _blipW = _size * _rs * pixelW;
            private _blipH = _size * _rs * pixelH;
            private _alpha = [1, 0.5] select _edge;
            private _blip = _blips select _blipIndex;
            _blip ctrlSetTextColor ([_color + [_alpha], _warning + [_pulse]] select _isDown);
            _blip ctrlSetPosition [_ox + _across * _mx - _blipW / 2, _oy - _ahead * _my - _blipH / 2, _blipW, _blipH];
            _blip ctrlSetAngle [(((getDirVisual _member) - _heading) + 360) mod 360, 0.5, 0.5];
            _blip ctrlCommit 0;
            _blip ctrlShow true;
            _blipIndex = _blipIndex + 1;
        };
    } forEach _squad;
    for "_i" from _blipIndex to (count _blips - 1) do {(_blips select _i) ctrlShow false};
};
