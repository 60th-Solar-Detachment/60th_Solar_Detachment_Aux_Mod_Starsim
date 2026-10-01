/*
 * Refreshes the Squad Cameras menu. Called 4 times a second while it's open (fn_hudCamOpen), and straight away when
 * a squad member, view mode or Feed Off is picked. The camera itself is run by solar_60th_fnc_hudUpdate.
 *
 * Squad list: every squad member but you, with LIVE (has a helmet cam), NO CAM, DOWN or IN VEHICLE
 * Preview:    the picked member's helmet cam, with their name, distance and view mode over it,
 *             or why there's no feed
 */
private _display = uiNamespace getVariable ["solar_60th_hud_camDialog", displayNull];
if (isNull _display) exitWith {};

private _unit = call CBA_fnc_currentUnit;
if (!alive _unit || {!([_unit] call solar_60th_fnc_hudCanUse)}) exitWith {_display closeDisplay 2};

private _fnc_hex = {(_this select [0, 3]) call BIS_fnc_colorRGBtoHTML};
private _fnc_rgba = {params ["_color", "_alpha"]; (_color select [0, 3]) + [_alpha]};
private _fnc_escape = {
    ((_this regexReplace ["&", "&amp;"]) regexReplace ["<", "&lt;"]) regexReplace [">", "&gt;"]
};
private _accent = solar_60th_hud_colorAccent;
private _headerHex = solar_60th_hud_colorHeader call _fnc_hex;
private _textHex = solar_60th_hud_colorText call _fnc_hex;
private _warningHex = solar_60th_hud_colorWarning call _fnc_hex;
private _modeNames = ["NORMAL", "NIGHT", "THERMAL"];

// Squad
private _group = group _unit;
private _leader = leader _group;
private _members = (units _group) select {_x != _unit && {alive _x}};
private _leaderIndex = _members find _leader;
if (_leaderIndex > 0) then {_members = [_leader] + (_members - [_leader])};
solar_60th_hud_camMembers = _members;

private _camTarget = missionNamespace getVariable ["solar_60th_hud_camTarget", objNull];
if (!isNull _camTarget && {!(_camTarget in _members)}) then {
    _camTarget = objNull;
    solar_60th_hud_camTarget = objNull;
};

private _live = 0;
private _rows = [];
private _medic = [_unit] call solar_60th_fnc_hudIsMedic; // only medics see who is down
{
    private _hasCam = [_x] call solar_60th_fnc_hudHasCam;
    private _blocked = !isNull objectParent _x && {difficultyOption "thirdPersonView" == 0};
    private _state = switch (true) do {
        case (!_hasCam): {["NO CAM", [1, 1, 1, 0.35]]};
        case (_blocked): {["IN VEHICLE", (solar_60th_hud_colorHeader select [0, 3]) + [0.7]]};
        case (_medic && {_x getVariable ["ACE_isUnconscious", false]}): {["LIVE  DOWN", (solar_60th_hud_colorWarning select [0, 3]) + [1]]};
        default {["LIVE", [_accent, 1] call _fnc_rgba]};
    };
    if (_hasCam && {!_blocked}) then {_live = _live + 1};
    private _tags = ["", "  SL"] select (_x == _leader);
    _rows pushBack [
        format ["%1  %2%3", _forEachIndex + 1, name _x, _tags],
        [[solar_60th_hud_colorText, 1] call _fnc_rgba, [1, 1, 1, 0.45]] select !_hasCam,
        _state select 0,
        _state select 1,
        _forEachIndex
    ];
} forEach _members;

private _list = _display displayCtrl 201;
[_list, _rows] call solar_60th_fnc_medScannerFillList;
private _targetIndex = _members find _camTarget;
if (lbCurSel _list != _targetIndex) then {_list lbSetCurSel _targetIndex};

// Title
(_display displayCtrl 100) ctrlSetStructuredText parseText format [
    "<t size='1.3' font='PuristaBold' color='%1'>SQUAD CAMS</t><t size='1.3' font='PuristaLight' color='%1'>  //  HELMET FEEDS</t>",
    _headerHex
];
private _time = date;
(_display displayCtrl 101) ctrlSetStructuredText parseText format [
    "<t align='right' size='1.05' font='PuristaBold' color='%1'>%2 LIVE</t><t align='right' size='1.05' color='%3'>     %4  //  %5:%6</t>",
    _accent call _fnc_hex, _live, _headerHex, toUpper ((groupId _group) call _fnc_escape),
    [_time select 3, 2] call CBA_fnc_formatNumber, [_time select 4, 2] call CBA_fnc_formatNumber
];

// Preview
private _status = missionNamespace getVariable ["solar_60th_hud_camStatus", "NO FEED"];
if (isNull _camTarget) then {_status = "PICK A SQUAD MEMBER"};
private _preview = _display displayCtrl 301;
_preview ctrlShow (_status == "");

private _statusCtrl = _display displayCtrl 303;
_statusCtrl ctrlShow (_status != "");
_statusCtrl ctrlSetStructuredText parseText format [
    "<t size='1.4' align='center' font='PuristaBold' color='%1'>%2</t>",
    [_warningHex, _headerHex] select (isNull _camTarget), _status
];

private _pulse = (floor (diag_tickTime * 2)) mod 2 == 0;
private _previewTitle = _display displayCtrl 302;
if (isNull _camTarget) then {
    _previewTitle ctrlShow false;
} else {
    _previewTitle ctrlShow true;
    _previewTitle ctrlSetStructuredText parseText format [
        "<t size='0.95' font='PuristaBold' color='%1'>%2</t><t size='0.95' font='PuristaBold' color='%3'>  %4</t><t size='0.8' color='%5'>   %6M</t><t size='0.8' align='right' font='PuristaBold' color='%5'>%7</t>",
        ["#ff3333", "#551111"] select (!_pulse || {_status != ""}), ["REC", "OFFLINE"] select (_status != ""),
        _textHex, toUpper ((name _camTarget) call _fnc_escape), _headerHex, round (_unit distance _camTarget),
        _modeNames select solar_60th_hud_camViewMode
    ];
};

// View mode buttons: the active one is lit
{
    private _button = _display displayCtrl (400 + _forEachIndex);
    _button ctrlSetBackgroundColor ([_accent, [0.2, 0.7] select (_forEachIndex == solar_60th_hud_camViewMode)] call _fnc_rgba);
} forEach _modeNames;
(_display displayCtrl 410) ctrlEnable (!isNull _camTarget);

// Hint
(_display displayCtrl 500) ctrlSetStructuredText parseText format [
    "<t size='0.65' font='PuristaLight' color='%1'>PICK A SQUAD MEMBER TO WATCH THEIR HELMET CAM   //   CLOSE TO KEEP THEIR FEED ON YOUR HUD   //   FEED OFF TO CLEAR IT</t><t size='0.75' align='right' font='ls_aurebesh' color='%2'>60TH SOLAR</t>",
    _headerHex, _accent call _fnc_hex
];
