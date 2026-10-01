/*
 * Shows, hides and refreshes the Med Scanner HUD. Called by the loop in fn_medScannerInit.
 *
 * Clone helmet style, like the 60th HUD: accent corner brackets, a rule along the top and a header tab.
 *
 * Two tiers (solar_60th_fnc_medScannerTier): basic for medics (MED-FLD), advanced for doctors (MED-ADV).
 *
 * Header: [MED-FLD / MED-ADV] <live dot> <callsign> <FIELD MEDIC / DOCTOR> ..... <n> CRIT  <n> INJ  <OK>/<squad size>
 *         Squad health bar underneath, split by status
 * Rows:   <squad number or > for you> <name> [SL] [MED] ....... <distance> <bearing>  OK / INJURED / CRITICAL / KIA
 *         Injured and critical rows also get a blood bar and a detail line.
 *         Advanced: DOWN 1:24  BLOOD 72%  HR 128  SpO2 91%  VF  CPR  AIRWAY  TENSION PTX  BLEEDING  TQ 3:42 ...
 *         Basic:    DOWN 1:24  BLOOD 72%  CARDIAC ARREST  CPR  BLEEDING  TQ 3:42  FRACTURE
 * Footer: PRIORITY <worst, then nearest casualty>, +N MORE past 12 members, and (advanced) the scanner interface key
 *
 * Critical rows pulse, and injured squad members in range get a marker in the world
 * (drawn by the Draw3D handler in fn_medScannerInit). All of it can be turned off in the options.
 */
private _unit = call CBA_fnc_currentUnit;
private _layer = "solar_60th_medScanner";
private _display = uiNamespace getVariable ["solar_60th_medScanner_display", displayNull];
private _tier = [_unit] call solar_60th_fnc_medScannerTier;
private _advanced = _tier == 2;

private _show = solar_60th_medScanner_enabled
    && {!solar_60th_medScanner_hidden}
    && {alive _unit}
    && {isNull curatorCamera}
    && {!visibleMap}
    && {_tier > 0};

if (!_show) exitWith {
    solar_60th_medScanner_markerList = [];
    solar_60th_medScanner_priority = objNull;
    if (!isNull _display) then {
        _layer cutText ["", "PLAIN"];
        uiNamespace setVariable ["solar_60th_medScanner_display", displayNull];
    };
};

if (isNull _display) then {
    _layer cutRsc ["solar_60th_RscMedScanner", "PLAIN", -1, false];
    _display = uiNamespace getVariable ["solar_60th_medScanner_display", displayNull];
};
if (isNull _display) exitWith {};

private _controls = _display getVariable ["solar_60th_medScanner_controls", []];
if (_controls isEqualTo []) then {
    _controls = [_display] call solar_60th_fnc_medScannerCreate;
};
_controls params ["_headerCtrls", "_rowCtrls", "_footerCtrls", "_bracketCtrls", "_holoCtrls"];

private _group = group _unit;
private _leader = leader _group;
private _members = [_unit] call solar_60th_fnc_medScannerSquad;

// Entries: [squad number, name, unit, vitals, distance, bearing]
private _entries = [];
{
    _x params ["_name", "_member"];
    _entries pushBack [
        _forEachIndex + 1, _name, _member,
        [_member] call solar_60th_fnc_medScannerVitals,
        _unit distance _member, _unit getDir _member
    ];
} forEach _members;
private _squadOrder = +_entries;

// Most urgent first: critical, injured, OK, then KIA. Squad order breaks ties
if (solar_60th_medScanner_sort == 1) then {
    private _keyed = _entries apply {[[2, 1, 0, 3] select ((_x select 3) get "status"), _x select 0]};
    _keyed sort true;
    _entries = _keyed apply {_squadOrder select ((_x select 1) - 1)};
};

// Colours from the addon options
private _fnc_hex = {(_this select [0, 3]) call BIS_fnc_colorRGBtoHTML};
private _fnc_rgba = {params ["_color", "_alpha"]; (_color select [0, 3]) + [_alpha]};
private _statusRGB = [
    solar_60th_medScanner_colorOK,
    solar_60th_medScanner_colorInjured,
    solar_60th_medScanner_colorCritical,
    solar_60th_medScanner_colorKIA
];
private _statusHex = _statusRGB apply {_x call _fnc_hex};
private _statusLabels = ["OK", "INJURED", "CRITICAL", "KIA"];
private _colorHeader = solar_60th_medScanner_colorHeader call _fnc_hex;
private _colorName = solar_60th_medScanner_colorName call _fnc_hex;
private _accent = solar_60th_medScanner_colorAccent;

// Names and callsigns are player text, so escape anything structured text would read as markup
private _fnc_escape = {
    ((_this regexReplace ["&", "&amp;"]) regexReplace ["<", "&lt;"]) regexReplace [">", "&gt;"]
};
private _fnc_where = {
    params ["_distance", "_bearing"];
    private _range = if (_distance < 1000) then {format ["%1M", round _distance]} else {format ["%1KM", (round (_distance / 100)) / 10]};
    format ["%1 %2", _range, ["N", "NE", "E", "SE", "S", "SW", "W", "NW"] select ((round (_bearing / 45)) mod 8)]
};
private _fnc_downTime = {
    private _since = _this getVariable ["solar_60th_medScanner_downSince", -1];
    [CBA_missionTime - _since] call solar_60th_fnc_medScannerTime
};

// Counts per status, for the header
private _counts = [0, 0, 0, 0];
{
    private _status = (_x select 3) get "status";
    _counts set [_status, (_counts select _status) + 1];
} forEach _entries;

// Casualties: injured or critical squad members other than you
private _casualties = _entries select {
    ((_x select 3) get "status") in [1, 2] && {(_x select 2) != _unit}
};

// World markers: [unit, colour, label] for the Draw3D handler
solar_60th_medScanner_markerList = if (solar_60th_medScanner_markers) then {
    (_casualties select {(_x select 4) <= solar_60th_medScanner_markerRange}) apply {
        private _status = (_x select 3) get "status";
        private _label = [_x select 1, format ["%1  DOWN %2", _x select 1, (_x select 2) call _fnc_downTime]] select (_status == 2);
        [_x select 2, [_statusRGB select _status, 1] call _fnc_rgba, _label]
    }
} else {[]};

// Priority: worst status first, then nearest. The scanner interface opens on them
private _priority = [];
if (_casualties isNotEqualTo []) then {
    private _keyed = _casualties apply {[-((_x select 3) get "status"), _x select 4, _x select 0]};
    _keyed sort true;
    _priority = _squadOrder select (((_keyed select 0) select 2) - 1);
};
// Both sides of an [a, b] select are evaluated, so this has to be an if: _priority is empty with no casualties
solar_60th_medScanner_priority = if (_priority isEqualTo []) then {objNull} else {_priority select 2};

// Layout
private _s = solar_60th_medScanner_textSize;
private _small = 0.8;
private _interval = solar_60th_medScanner_interval;
private _pulse = !(missionNamespace getVariable ["solar_60th_medScanner_pulse", false]);
solar_60th_medScanner_pulse = _pulse;

// Position and width from the layout editor (Options > Game > Layout)
("solar_60th_medScanner_grid" call solar_60th_fnc_hudLayout) params ["_posX", "_posY", "_w"];
private _accentW = 0.0035; // inset from the panel's left edge, clear of the corner brackets
private _padX = 0.006 * _s;
private _padY = 0.006 * _s;
private _gap = 0.003 * _s;
private _stripW = 3 * pixelW;
private _barH = 0.0035 * _s;
private _innerX = _posX + _accentW + _padX;
private _innerW = _w - _accentW - 2 * _padX;

// Sets structured text and fits the control's height to it. Returns the height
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
// Fades between full and _fade over one update, alternating each update. Call after the control is positioned
private _fnc_pulse = {
    params ["_ctrl", "_fade"];
    _ctrl ctrlSetFade ([_fade, 0] select _pulse);
    _ctrl ctrlCommit _interval;
};
private _fnc_noPulse = {
    _this ctrlSetFade 0;
    _this ctrlCommit 0;
};

// Header: MED-SCN tab, live dot, callsign ........ <n> CRIT  <n> INJ  <OK>/<squad size>
_headerCtrls params ["_band", "_dot", "_title", "_healthBars", "_tab", "_tabText"];
private _y = _posY;
private _tabW = 0.075 * _s;
private _tabH = 0.026 * _s;
private _dotH = 0.009 * _s;
private _dotW = _dotH * pixelW / pixelH;
private _titleLeft = _innerX + _tabW + _padX + _dotW + _padX;

private _headerText = format [
    "<t size='%1' font='PuristaMedium' color='%2'>%3</t><t size='%4' font='PuristaBold' color='%5'>   %6</t>",
    _s * 1.05, _colorHeader, toUpper ((groupId _group) call _fnc_escape),
    _s * 0.7, _accent call _fnc_hex, ["FIELD MEDIC", "DOCTOR"] select _advanced
];
private _fnc_summary = {
    params ["_text", "_color"];
    format ["<t size='%1' align='right' font='PuristaBold' color='%2'>%3</t>", _s * 0.9, _color, _text]
};
if ((_counts select 2) > 0) then {
    _headerText = _headerText + ([format ["%1 CRIT   ", _counts select 2], _statusHex select 2] call _fnc_summary);
};
if ((_counts select 1) > 0) then {
    _headerText = _headerText + ([format ["%1 INJ   ", _counts select 1], _statusHex select 1] call _fnc_summary);
};
_headerText = _headerText
    + ([str (_counts select 0), _statusHex select 0] call _fnc_summary)
    + ([format ["/%1", count _entries], _colorHeader] call _fnc_summary);

private _titleW = _innerX + _innerW - _titleLeft;
private _headerH = [_title, _headerText, _titleLeft, _y + _padY, _titleW] call _fnc_setText;
private _headRowH = _headerH max _tabH;
_title ctrlSetPosition [_titleLeft, _y + _padY + (_headRowH - _headerH) / 2, _titleW, _headerH];
_title ctrlCommit 0;
private _healthH = 2 * pixelH * _s max (2 * pixelH);
private _bandH = _headRowH + 2 * _padY + _healthH;
[_band, [_accent, 0.08] call _fnc_rgba, [_posX, _y, _w, _bandH]] call _fnc_setBox;

[_tab, [_accent, 0.9] call _fnc_rgba, [_innerX, _y + _padY, _tabW, _tabH]] call _fnc_setBox;
private _tabTextH = [_tabText, format ["<t size='%1' align='center' font='PuristaBold' color='#141414'>%2</t>", _s * 0.85, ["MED-FLD", "MED-ADV"] select _advanced], _innerX, _y + _padY, _tabW] call _fnc_setText;
_tabText ctrlSetPosition [_innerX, _y + _padY + (_tabH - _tabTextH) / 2, _tabW, _tabTextH];
_tabText ctrlCommit 0;

// Live dot: blinks green while scanning, red while anyone is critical
private _dotColor = [_statusRGB select 0, _statusRGB select 2] select ((_counts select 2) > 0);
[_dot, [_dotColor, 1] call _fnc_rgba, [_innerX + _tabW + _padX, _y + (_bandH - _healthH - _dotH) / 2, _dotW, _dotH]] call _fnc_setBox;
[_dot, 0.8] call _fnc_pulse;

// Squad health bar along the bottom of the band: one segment per status, sized by head count
private _barLeft = _posX;
private _barTotal = _w;
private _barTop = _y + _bandH - _healthH;
{
    private _share = if (_entries isEqualTo []) then {0} else {(_counts select _forEachIndex) / count _entries};
    if (_share > 0) then {
        [_x, [_statusRGB select _forEachIndex, 0.9] call _fnc_rgba, [_barLeft, _barTop, _barTotal * _share, _healthH]] call _fnc_setBox;
        _barLeft = _barLeft + _barTotal * _share;
    } else {
        _x ctrlShow false;
    };
} forEach _healthBars;
_y = _y + _bandH + _gap;

// Rows
private _textLeft = _innerX + _stripW + _padX;
private _textW = _innerW - _stripW - 2 * _padX;
{
    _x params ["_bg", "_strip", "_barBg", "_barFill", "_main", "_detail"];

    if (_forEachIndex >= count _entries) then {
        {_x ctrlShow false} forEach _x;
    } else {
        (_entries select _forEachIndex) params ["_number", "_name", "_member", "_vitals", "_distance", "_bearing"];
        private _status = _vitals get "status";
        private _isYou = _member == _unit;
        private _rowTop = _y;

        // Main line
        private _shortName = [_name, (_name select [0, 15]) + ".."] select (count _name > 17);
        private _marker = [str _number, "&gt;"] select _isYou;
        private _nameColor = [_colorName, _statusHex select 3] select (_status == 3);
        private _tags = "";
        if (_member == _leader) then {
            _tags = _tags + format ["  <t size='%1' color='%2'>SL</t>", _s * _small, _colorHeader];
        };
        private _medic = _vitals get "medic";
        if (_medic > 0) then {
            _tags = _tags + format ["  <t size='%1' color='%2'>%3</t>", _s * _small, _accent call _fnc_hex, ["MED", "DOC"] select (_medic > 1)];
        };
        private _where = ["YOU", [_distance, _bearing] call _fnc_where] select !_isYou;

        private _mainText = format ["<t size='%1' color='%2'>%3  </t>", _s * _small, _colorHeader, _marker]
            + format ["<t size='%1' color='%2'>%3</t>%4", _s, _nameColor, _shortName call _fnc_escape, _tags]
            + format ["<t size='%1' align='right' color='%2'>%3   </t>", _s * _small, _colorHeader, _where]
            + format ["<t size='%1' align='right' font='PuristaBold' color='%2'>%3</t>", _s, _statusHex select _status, _statusLabels select _status];

        private _rowH = ([_main, _mainText, _textLeft, _rowTop + _gap, _textW] call _fnc_setText) + 2 * _gap;

        // Vitals: blood bar and a detail line, for injured and critical
        if (solar_60th_medScanner_details && {_status in [1, 2]}) then {
            private _blood = _vitals get "blood";
            // Green above 85% (ACE's class II hemorrhage line), yellow above 70%, red below
            private _bloodRGB = _statusRGB select (switch (true) do {
                case (_blood >= 0.85): {0};
                case (_blood >= 0.7): {1};
                default {2};
            });
            private _barTop = _rowTop + _rowH;
            [_barBg, [1, 1, 1, 0.12], [_textLeft, _barTop, _textW, _barH]] call _fnc_setBox;
            [_barFill, [_bloodRGB, 1] call _fnc_rgba, [_textLeft, _barTop, _textW * _blood, _barH]] call _fnc_setBox;

            private _heartRate = _vitals get "hr";
            private _spo2 = _vitals get "spo2";
            private _fnc_value = {
                params ["_label", "_value", "_bad"];
                format ["<t size='%1' color='%2'>%3 </t><t size='%1' font='PuristaBold' color='%4'>%5   </t>", _s * _small, _colorHeader, _label, [_colorName, _statusHex select 2] select _bad, _value]
            };
            private _detailText = "";
            if (_status == 2) then {
                _detailText = format ["<t size='%1' font='PuristaBold' color='%2'>DOWN %3   </t>", _s * _small, _statusHex select 2, _member call _fnc_downTime];
            };
            _detailText = _detailText
                + format ["<t size='%1' color='%2'>BLOOD </t><t size='%1' font='PuristaBold' color='%3'>%4   </t>", _s * _small, _colorHeader, _bloodRGB call _fnc_hex, (str round (_blood * 100)) + "%"];
            // Basic: no vitals, and only what a field medic can see and treat
            private _flags = _vitals get "flags";
            if (_advanced) then {
                _detailText = _detailText
                    + (["HR", round _heartRate, _heartRate < 40 || {_heartRate > 140}] call _fnc_value)
                    + (["SpO2", (str round _spo2) + "%", _spo2 < 90] call _fnc_value);
            } else {
                _flags = _flags apply {[_x, "CARDIAC ARREST"] select (_x in ["ASYSTOLE", "PEA", "VF", "VT"])};
                _flags = _flags select {
                    private _flag = _x;
                    ["UNCONSCIOUS", "CARDIAC ARREST", "CPR", "BLEEDING", "TQ ", "FRACTURE"] findIf {(_flag find _x) == 0} >= 0
                };
            };
            _detailText = _detailText + format ["<t size='%1' font='PuristaBold' color='%2'>%3</t>", _s * _small, _statusHex select _status, _flags joinString "  "];

            private _detailH = [_detail, _detailText, _textLeft, _barTop + _barH + _gap, _textW] call _fnc_setText;
            _rowH = _rowH + _barH + _detailH + 2 * _gap;
        } else {
            {_x ctrlShow false} forEach [_barBg, _barFill, _detail];
        };

        // Row background: tinted for casualties and your own row, faint stripes for the rest
        private _bgColor = switch (true) do {
            case (_status == 2): {[_statusRGB select 2, 0.2] call _fnc_rgba};
            case (_status == 1): {[_statusRGB select 1, 0.1] call _fnc_rgba};
            case (_isYou): {[_accent, 0.12] call _fnc_rgba};
            default {[1, 1, 1, [0.04, 0] select (_forEachIndex mod 2 == 1)]};
        };
        [_bg, _bgColor, [_innerX, _rowTop, _innerW, _rowH]] call _fnc_setBox;
        [_strip, [_statusRGB select _status, 1] call _fnc_rgba, [_innerX, _rowTop, _stripW, _rowH]] call _fnc_setBox;
        if (_status == 2) then {
            [_bg, 0.7] call _fnc_pulse;
            [_strip, 0.7] call _fnc_pulse;
        } else {
            _bg call _fnc_noPulse;
            _strip call _fnc_noPulse;
        };

        _y = _rowTop + _rowH + _gap;
    };
} forEach _rowCtrls;

// Footer: priority casualty, overflow and the scanner interface key
_footerCtrls params ["_divider", "_footerText"];
private _footerLines = [];
if (_priority isNotEqualTo []) then {
    _priority params ["", "_name", "_member", "_vitals", "_distance", "_bearing"];
    private _status = _vitals get "status";
    private _line = format [
        "<t size='%1' font='PuristaBold' color='%2'>PRIORITY   </t><t size='%1' font='PuristaMedium' color='%3'>%4   </t><t size='%1' font='PuristaBold' color='%5'>%6   </t><t size='%1' font='PuristaMedium' color='%2'>%7</t>",
        _s * _small, _colorHeader, _colorName, toUpper (_name call _fnc_escape),
        _statusHex select _status, _statusLabels select _status, [_distance, _bearing] call _fnc_where
    ];
    private _extra = count _entries - count _rowCtrls;
    if (_extra > 0) then {
        _line = _line + format ["<t size='%1' align='right' color='%2'>+%3 MORE</t>", _s * _small, _colorHeader, _extra];
    };
    _footerLines pushBack _line;
};

private _keybind = ["60th Solar Detachment", "solar_60th_medScanner_open"] call CBA_fnc_getKeybind;
if (_advanced && {!isNil "_keybind"}) then {
    (_keybind select 5) params [["_key", -1], ["_modifiers", [false, false, false]]];
    if (_key > 0) then {
        _footerLines pushBack format [
            "<t size='%1' font='PuristaMedium' color='%2'>[%3]  OPEN SCANNER</t>",
            _s * 0.7, _colorHeader, ([_key, _modifiers] call CBA_fnc_localizeKey) call _fnc_escape
        ];
    };
};

if (_footerLines isEqualTo []) then {
    {_x ctrlShow false} forEach _footerCtrls;
} else {
    [_divider, [solar_60th_medScanner_colorHeader, 0.3] call _fnc_rgba, [_innerX, _y, _innerW, pixelH]] call _fnc_setBox;
    _y = _y + pixelH + _gap;
    _y = _y + ([_footerText, _footerLines joinString "<br/>", _innerX, _y, _innerW] call _fnc_setText);
};

// Footer strip inside the brackets: unit code on the left, the scanner's name in Aurebesh on the right
_holoCtrls params ["_scan", "_aure"];
_y = _y + _gap;
_y = _y + ([
    _aure,
    format [
        "<t size='%1' font='PuristaLight' color='#80%2'>60TH // SD</t><t size='%3' align='right' font='ls_aurebesh' color='#BF%4'>%5</t>",
        _s * 0.6, (solar_60th_medScanner_colorHeader call _fnc_hex) select [1], _s * 0.75, (_accent call _fnc_hex) select [1],
        ["FIELD MEDIC", "MEDICAL SCAN"] select _advanced
    ],
    _innerX, _y, _innerW
] call _fnc_setText);

// Panel, clone helmet style: background, a faint rule along the top and an accent L in each corner
private _h = _y - _posY + _padY;
private _background = _display displayCtrl 1;
_background ctrlSetBackgroundColor solar_60th_medScanner_colorBackground;
_background ctrlSetPosition [_posX, _posY, _w, _h];
_background ctrlCommit 0;

private _rule = _display displayCtrl 2;
_rule ctrlSetBackgroundColor ([_accent, 0.45] call _fnc_rgba);
_rule ctrlSetPosition [_posX, _posY, _w, pixelH];
_rule ctrlCommit 0;

private _thickW = 2 * pixelW;
private _thickH = 2 * pixelH;
private _armW = 0.012 * _s;
private _armH = _armW * pixelH / pixelW;
private _right = _posX + _w;
private _bottom = _posY + _h;
private _bracketColor = [_accent, 1] call _fnc_rgba;
{
    [_bracketCtrls select _forEachIndex, _bracketColor, _x] call _fnc_setBox;
} forEach [
    [_posX, _posY, _armW, _thickH], [_posX, _posY, _thickW, _armH],
    [_right - _armW, _posY, _armW, _thickH], [_right - _thickW, _posY, _thickW, _armH],
    [_posX, _bottom - _thickH, _armW, _thickH], [_posX, _bottom - _armH, _thickW, _armH],
    [_right - _armW, _bottom - _thickH, _armW, _thickH], [_right - _thickW, _bottom - _armH, _thickW, _armH]
];

// Holo: a faint scan line sweeping down the panel every 3 seconds (restarted when the last sweep finishes, so it
// animates smoothly between updates)
if (ctrlCommitted _scan) then {
    _scan ctrlSetBackgroundColor ([_accent, 0.22] call _fnc_rgba);
    _scan ctrlSetPosition [_posX, _posY, _w, 2 * pixelH];
    _scan ctrlSetFade 0;
    _scan ctrlCommit 0;
    _scan ctrlSetPosition [_posX, _bottom - 2 * pixelH, _w, 2 * pixelH];
    _scan ctrlSetFade 1;
    _scan ctrlCommit 3;
};
_scan ctrlShow true;
