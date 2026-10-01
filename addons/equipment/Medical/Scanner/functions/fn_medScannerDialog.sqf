/*
 * Refreshes the Med Scanner interface. Called twice a second while it's open (fn_medScannerOpen), and straight away
 * when a squad member or body part is picked. Closes it if the player loses doctor access (helmet off, medic class
 * changed) or dies.
 *
 * Squad list:  every squad member with status, pick one to scan them
 * Patient:     name, status, time down, triage card, distance and bearing
 * Body:        ACE's body image (bleeding, damage, tourniquets, fractures), click a part to inspect it
 * Vitals:      heart rate, blood pressure, SpO2, respiratory rate, temperature, blood volume
 * Full scan:   everything wrong with them (solar_60th_fnc_medScannerScan)
 * Body part:   ACE's injury list for the picked part, including KAT's additions
 * Log:         ACE's treatment log
 */
private _display = uiNamespace getVariable ["solar_60th_medScanner_dialog", displayNull];
if (isNull _display) exitWith {};

private _unit = call CBA_fnc_currentUnit;
if (!alive _unit || {([_unit] call solar_60th_fnc_medScannerTier) < 2}) exitWith {
    _display closeDisplay 2;
};

private _kat = solar_60th_medScanner_kat;
private _pulse = !(_display getVariable ["solar_60th_medScanner_pulse", false]);
_display setVariable ["solar_60th_medScanner_pulse", _pulse];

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
private _accentHex = solar_60th_medScanner_colorAccent call _fnc_hex;

private _fnc_escape = {
    ((_this regexReplace ["&", "&amp;"]) regexReplace ["<", "&lt;"]) regexReplace [">", "&gt;"]
};
private _fnc_where = {
    params ["_distance", "_bearing"];
    private _range = if (_distance < 1000) then {format ["%1M", round _distance]} else {format ["%1KM", (round (_distance / 100)) / 10]};
    format ["%1 %2", _range, ["N", "NE", "E", "SE", "S", "SW", "W", "NW"] select ((round (_bearing / 45)) mod 8)]
};
// Severity for a value: [value, critical below, warning below, warning above, critical above] -> 0 good, 1 warning, 2 critical
private _fnc_range = {
    params ["_value", "_critLow", "_warnLow", "_warnHigh", "_critHigh"];
    switch (true) do {
        case (_value < _critLow || {_value > _critHigh}): {2};
        case (_value < _warnLow || {_value > _warnHigh}): {1};
        default {0};
    };
};

// Squad
private _group = group _unit;
private _leader = leader _group;
private _members = [_unit] call solar_60th_fnc_medScannerSquad;
private _vitals = _members apply {[_x select 1] call solar_60th_fnc_medScannerVitals};

private _target = missionNamespace getVariable ["solar_60th_medScanner_target", _unit];
private _targetIndex = _members findIf {(_x select 1) == _target};
if (_targetIndex == -1) then {
    _targetIndex = 0 max (_members findIf {(_x select 1) == _unit});
    _target = (_members select _targetIndex) select 1;
    solar_60th_medScanner_target = _target;
};
private _targetVitals = _vitals select _targetIndex;
private _status = _targetVitals get "status";

private _rows = [];
private _counts = [0, 0, 0, 0];
{
    _x params ["_name", "_member"];
    private _memberVitals = _vitals select _forEachIndex;
    private _memberStatus = _memberVitals get "status";
    _counts set [_memberStatus, (_counts select _memberStatus) + 1];

    private _tags = "";
    if (_member == _leader) then {_tags = _tags + "  SL"};
    private _medic = _memberVitals get "medic";
    if (_medic > 0) then {_tags = _tags + (["  MED", "  DOC"] select (_medic > 1))};

    private _right = _statusLabels select _memberStatus;
    if (_memberStatus == 2) then {
        private _since = _member getVariable ["solar_60th_medScanner_downSince", -1];
        if (_since >= 0) then {_right = format ["%1  %2", [CBA_missionTime - _since] call solar_60th_fnc_medScannerTime, _right]};
    };

    _rows pushBack [
        format ["%1  %2%3", [str (_forEachIndex + 1), ">"] select (_member == _unit), _name, _tags],
        [[solar_60th_medScanner_colorName, solar_60th_medScanner_colorKIA] select (_memberStatus == 3), 1] call _fnc_rgba,
        _right,
        [_statusRGB select _memberStatus, 1] call _fnc_rgba,
        _forEachIndex
    ];
} forEach _members;

solar_60th_medScanner_dialogMembers = _members;
private _squadList = _display displayCtrl 201;
[_squadList, _rows] call solar_60th_fnc_medScannerFillList;
if (lbCurSel _squadList != _targetIndex) then {
    _squadList lbSetCurSel _targetIndex;
};

// Title
private _time = date;
(_display displayCtrl 101) ctrlSetStructuredText parseText format [
    "<t size='1.3' font='PuristaBold' color='%1'>SQUAD TRIAGE</t><t size='1.3' font='PuristaLight' color='%1'>  //  DOCTOR ACCESS</t>",
    _colorHeader
];
private _summary = [];
if ((_counts select 2) > 0) then {_summary pushBack format ["<t color='%1'>%2 CRITICAL</t>", _statusHex select 2, _counts select 2]};
if ((_counts select 1) > 0) then {_summary pushBack format ["<t color='%1'>%2 INJURED</t>", _statusHex select 1, _counts select 1]};
_summary pushBack format ["<t color='%1'>%2 OK</t>", _statusHex select 0, _counts select 0];
if ((_counts select 3) > 0) then {_summary pushBack format ["<t color='%1'>%2 KIA</t>", _statusHex select 3, _counts select 3]};
(_display displayCtrl 102) ctrlSetStructuredText parseText format [
    "<t align='right' size='1.05' font='PuristaBold'>%1</t><t align='right' size='1.05' color='%2'>     %3  //  %4:%5</t>",
    _summary joinString "   ", _colorHeader, toUpper ((groupId _group) call _fnc_escape),
    [_time select 3, 2] call CBA_fnc_formatNumber, [_time select 4, 2] call CBA_fnc_formatNumber
];

// Live dot: blinks, red while anyone is critical
private _dot = _display displayCtrl 100;
_dot ctrlSetBackgroundColor ([[_statusRGB select 0, _statusRGB select 2] select ((_counts select 2) > 0), 1] call _fnc_rgba);
_dot ctrlSetFade ([0.8, 0] select _pulse);
_dot ctrlCommit 0.5;

// Patient
private _targetName = (_members select _targetIndex) select 0;
private _tags = "";
if (_target == _unit) then {_tags = _tags + format ["  <t size='0.8' color='%1'>YOU</t>", _accentHex]};
if (_target == _leader) then {_tags = _tags + format ["  <t size='0.8' color='%1'>SL</t>", _colorHeader]};
private _medic = _targetVitals get "medic";
if (_medic > 0) then {_tags = _tags + format ["  <t size='0.8' color='%1'>%2</t>", _accentHex, ["MEDIC", "DOCTOR"] select (_medic > 1)]};
(_display displayCtrl 300) ctrlSetStructuredText parseText format [
    "<t size='1.25' font='PuristaBold' color='%1'>%2</t>%3<t size='1.25' align='right' font='PuristaBold' color='%4'>%5</t>",
    _colorName, toUpper (_targetName call _fnc_escape), _tags, _statusHex select _status, _statusLabels select _status
];

private _info = [];
if (_status == 2) then {
    private _since = _target getVariable ["solar_60th_medScanner_downSince", -1];
    if (_since >= 0) then {
        _info pushBack format ["<t color='%1' font='PuristaBold'>DOWN %2</t>", _statusHex select 2, [CBA_missionTime - _since] call solar_60th_fnc_medScannerTime];
    };
};
private _triage = _target getVariable ["ace_medical_triageLevel", 0];
if (_triage > 0) then {
    // Minimal, delayed, immediate and deceased share the OK, injured, critical and KIA colours
    _info pushBack format ["<t color='%1'>TRIAGE %2</t>", _statusHex select (_triage - 1), ["MINIMAL", "DELAYED", "IMMEDIATE", "DECEASED"] select (_triage - 1)];
};
private _where = if (_target == _unit) then {"SELF SCAN"} else {[_unit distance _target, _unit getDir _target] call _fnc_where};
_info pushBack format ["<t color='%1'>%2</t>", _colorHeader, _where];
private _flags = _targetVitals get "flags";
if (_flags isNotEqualTo []) then {
    _info pushBack format ["<t color='%1' font='PuristaBold'>%2</t>", _statusHex select _status, (_flags select [0, 3]) joinString "  "];
};
(_display displayCtrl 301) ctrlSetStructuredText parseText format ["<t size='0.8'>%1</t>", _info joinString "<t color='#555555'>   |   </t>"];
(_display displayCtrl 94) ctrlSetBackgroundColor ([_statusRGB select _status, 1] call _fnc_rgba);

// Body image and selected part
private _part = solar_60th_medScanner_bodyPart;
private _partNames = ["HEAD", "TORSO", "LEFT ARM", "RIGHT ARM", "LEFT LEG", "RIGHT LEG"];
[_display displayCtrl 6000, _target, _part] call ace_medical_gui_fnc_updateBodyImage;
(_display displayCtrl 310) ctrlSetStructuredText parseText format [
    "<t size='0.75' align='center' color='%1'>INSPECTING  </t><t size='0.75' align='center' font='PuristaBold' color='%2'>%3</t><t size='0.75' align='center' font='PuristaLight' color='%1'>   //   CLICK THE BODY TO PICK A PART</t>",
    _colorHeader, _colorName, _partNames select _part
];

// Vitals tiles: [value, unit, severity]
private _alive = alive _target;
private _arrest = _target getVariable ["ace_medical_inCardiacArrest", false];
private _heartRate = _target getVariable ["ace_medical_heartRate", 80];
(_target getVariable ["ace_medical_bloodPressure", [80, 120]]) params ["_bpLow", "_bpHigh"];
private _spo2 = _targetVitals get "spo2";
private _bloodVolume = _target getVariable ["ace_medical_bloodVolume", 6];
private _tiles = [
    [str round _heartRate, "bpm", [[_heartRate, 40, 50, 110, 140] call _fnc_range, 2] select _arrest],
    [format ["%1/%2", round _bpHigh, round _bpLow], "mmHg", [_bpHigh, 80, 100, 160, 190] call _fnc_range],
    [str round _spo2, "%", [_spo2, 85, 93, 101, 101] call _fnc_range],
    if (_kat) then {
        private _breathRate = _target getVariable ["kat_breathing_breathRate", 15];
        [str round _breathRate, "/min", [_breathRate, 6, 10, 22, 30] call _fnc_range]
    } else {["--", "", -1]},
    if (_kat) then {
        private _temperature = _target getVariable ["kat_hypothermia_unitTemperature", 37];
        [str ((round (_temperature * 10)) / 10), "C", [_temperature, 33, 35.5, 38, 40] call _fnc_range]
    } else {["--", "", -1]},
    [str ((round (_bloodVolume * 10)) / 10), format ["L  %1%2", round (_bloodVolume / 6 * 100), "%"], [_bloodVolume, 4.2, 5.1, 7, 7] call _fnc_range]
];
{
    _x params ["_value", "_units", "_severity"];
    if (!_alive) then {_value = "--"; _units = ""; _severity = -1};
    private _valueColor = switch (_severity) do {
        case 2: {_statusHex select 2};
        case 1: {_statusHex select 1};
        case 0: {_statusHex select 0};
        default {_colorHeader};
    };
    private _tileColor = switch (_severity) do {
        case 2: {[_statusRGB select 2, [0.12, 0.3] select _pulse] call _fnc_rgba};
        case 1: {[_statusRGB select 1, 0.12] call _fnc_rgba};
        default {[1, 1, 1, 0.05]};
    };
    private _bg = _display displayCtrl (400 + _forEachIndex);
    _bg ctrlSetBackgroundColor _tileColor;
    (_display displayCtrl (420 + _forEachIndex)) ctrlSetStructuredText parseText format [
        "<t size='2' font='PuristaBold' color='%1'>%2</t><t size='0.8' color='%3'> %4</t>",
        _valueColor, _value, _colorHeader, _units
    ];
} forEach _tiles;

// Full scan
[_display displayCtrl 501, [_target] call solar_60th_fnc_medScannerScan] call solar_60th_fnc_medScannerFillList;

// Body part injuries, through ACE's own list so KAT's additions show too
(_display displayCtrl 510) ctrlSetText format ["BODY PART // %1", _partNames select _part];
[_display displayCtrl 511, _target, _part] call ace_medical_gui_fnc_updateInjuryList;

// Treatment log, only rebuilt when it changes so it keeps its scroll position
private _log = _target getVariable ["ace_medical_log_activity", []];
private _logKey = [_target, _log];
if (_logKey isNotEqualTo (_display getVariable ["solar_60th_medScanner_log", []])) then {
    _display setVariable ["solar_60th_medScanner_log", +_logKey];
    private _logList = _display displayCtrl 521;
    [_logList, _log] call ace_medical_gui_fnc_updateLogList;
    if (lbSize _logList == 0) then {
        _logList lbAdd "No treatment yet";
        _logList lbSetColor [0, [1, 1, 1, 0.33]];
    };
    _logList lbSetCurSel -1;
};

// Hint
(_display displayCtrl 600) ctrlSetStructuredText parseText format [
    "<t size='0.6' font='PuristaLight' color='%1'>PICK A SQUAD MEMBER TO SCAN THEM   //   CLICK THE BODY TO INSPECT A PART   //   ESC TO CLOSE%2</t><t size='0.7' align='right' font='ls_aurebesh' color='%3'>REPUBLIC MEDICAL CORPS</t>",
    _colorHeader, ["", "   //   READINGS FROM OTHER PLAYERS UPDATE EVERY 10-20 SECONDS"] select (_target != _unit), _accentHex
];
