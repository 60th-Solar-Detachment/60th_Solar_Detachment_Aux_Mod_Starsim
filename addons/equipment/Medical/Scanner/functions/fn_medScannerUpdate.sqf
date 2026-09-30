/*
 * Shows, hides and refreshes the Med Scanner HUD. Called by the loop in fn_medScannerInit.
 *
 * Header: SQUAD // <group callsign> ........ <OK count>/<squad size>
 * Rows:   <number or > for you> <name> [LEAD] ..... OK / INJURED / CRITICAL / KIA (10 rows max)
 *
 * Dead members drop out of their group in Arma, so the squad list is remembered: a dead member stays
 * on as KIA until they respawn (same name, replaces the old row) or their body is deleted.
 */
private _unit = call CBA_fnc_currentUnit;
private _layer = "solar_60th_medScanner";
private _display = uiNamespace getVariable ["solar_60th_medScanner_display", displayNull];

private _show = solar_60th_medScanner_enabled
    && {!solar_60th_medScanner_hidden}
    && {alive _unit}
    && {isNull curatorCamera}
    && {!visibleMap}
    && {getNumber (configFile >> "CfgWeapons" >> hmd _unit >> "solar_60th_medScanner") == 1};

if (!_show) exitWith {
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

// Squad list: [[name, unit], ...], reset when the player changes group
private _group = group _unit;
if (_group isNotEqualTo (missionNamespace getVariable ["solar_60th_medScanner_group", grpNull])) then {
    solar_60th_medScanner_group = _group;
    solar_60th_medScanner_members = [];
};

private _current = units _group;
private _members = solar_60th_medScanner_members;
{
    private _name = name _x;
    private _index = _members findIf {(_x select 0) == _name};
    if (_index == -1) then {
        _members pushBack [_name, _x];
    } else {
        _members set [_index, [_name, _x]];
    };
} forEach _current;

// Keep current members, and dead ones whose body still exists. Anyone who left alive is dropped
_members = _members select {
    private _member = _x select 1;
    (_member in _current) || {!isNull _member && {!alive _member}}
};

// Squad leader at the top
private _leader = leader _group;
private _leaderIndex = _members findIf {(_x select 1) == _leader};
if (_leaderIndex > 0) then {
    private _leaderEntry = _members deleteAt _leaderIndex;
    _members = [_leaderEntry] + _members;
};
solar_60th_medScanner_members = _members;

// Colours from the addon options
private _fnc_hex = {(_this select [0, 3]) call BIS_fnc_colorRGBtoHTML};
private _colorHeader = solar_60th_medScanner_colorHeader call _fnc_hex;
private _colorName = solar_60th_medScanner_colorName call _fnc_hex;
private _statusColors = [
    solar_60th_medScanner_colorOK,
    solar_60th_medScanner_colorInjured,
    solar_60th_medScanner_colorCritical,
    solar_60th_medScanner_colorKIA
] apply {_x call _fnc_hex};
private _statusLabels = ["OK", "INJURED", "CRITICAL", "KIA"];

// Names and callsigns are player text, so escape anything structured text would read as markup
private _fnc_escape = {
    ((_this regexReplace ["&", "&amp;"]) regexReplace ["<", "&lt;"]) regexReplace [">", "&gt;"]
};

private _size = solar_60th_medScanner_textSize;
private _smallSize = _size * 0.75;
private _statuses = _members apply {[_x select 1] call solar_60th_fnc_medScannerStatus};
private _okCount = 0;
{
    if (_x isEqualTo 0) then {_okCount = _okCount + 1};
} forEach _statuses;

private _lines = [format [
    "<t size='%1' font='RobotoCondensedBold' color='%2'>SQUAD</t><t size='%1' color='%2'> // %3</t><t size='%1' align='right' font='RobotoCondensedBold' color='%4'>%5/%6</t>",
    _size, _colorHeader, (groupId _group) call _fnc_escape, _statusColors select 0, _okCount, count _members
]];

{
    _x params ["_name", "_member"];
    private _status = _statuses select _forEachIndex;
    private _marker = ["&gt;", str (_forEachIndex + 1)] select (_member != _unit);
    private _lead = ["", format [" <t size='%1' color='%2'>LEAD</t>", _smallSize, _colorHeader]] select (_member == _leader);
    private _nameColor = [_colorName, _statusColors select 3] select (_status == 3);

    _lines pushBack format [
        "<t size='%1' color='%2'>%3  </t><t size='%4' color='%5'>%6</t>%7<t size='%4' align='right' font='RobotoCondensedBold' color='%8'>%9</t>",
        _smallSize, _colorHeader, _marker,
        _size, _nameColor, _name call _fnc_escape, _lead,
        _statusColors select _status, _statusLabels select _status
    ];
} forEach (_members select [0, 10]);

// Layout
private _padding = 0.008 * _size;
private _accentWidth = 0.004;
private _posX = safeZoneX + solar_60th_medScanner_posX * safeZoneW;
private _posY = safeZoneY + solar_60th_medScanner_posY * safeZoneH;
private _w = solar_60th_medScanner_width * safeZoneW;

private _content = _display displayCtrl 3;
_content ctrlSetStructuredText parseText (_lines joinString "<br/>");
_content ctrlSetPosition [_posX + _accentWidth + _padding, _posY + _padding, _w - _accentWidth - 2 * _padding, 1];
_content ctrlCommit 0;
private _h = ctrlTextHeight _content;
_content ctrlSetPosition [_posX + _accentWidth + _padding, _posY + _padding, _w - _accentWidth - 2 * _padding, _h];
_content ctrlCommit 0;

private _background = _display displayCtrl 1;
_background ctrlSetBackgroundColor solar_60th_medScanner_colorBackground;
_background ctrlSetPosition [_posX, _posY, _w, _h + 2 * _padding];
_background ctrlCommit 0;

private _accent = _display displayCtrl 2;
_accent ctrlSetBackgroundColor solar_60th_medScanner_colorAccent;
_accent ctrlSetPosition [_posX, _posY, _accentWidth, _h + 2 * _padding];
_accent ctrlCommit 0;
