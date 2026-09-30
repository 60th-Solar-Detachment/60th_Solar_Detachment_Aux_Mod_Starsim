/*
 * Full medical scan of a unit for the scanner interface's CONDITIONS list: everything wrong with them, grouped by
 * system (status, airway, breathing, circulation, pain and drugs, injuries, exposure). Reads ACE's medical variables
 * and KAT Advanced Medical's when it's loaded. It reads the raw values, so it shows conditions KAT would normally
 * only reveal after a diagnosis (e.g. pneumothorax without a stethoscope). That is the point of the scanner.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Rows for solar_60th_fnc_medScannerFillList: [[text, colour, right text, right colour], ...] <ARRAY>
 */
params ["_unit"];

private _kat = solar_60th_medScanner_kat;
private _fnc_rgba = {(_this select [0, 3]) + [1]};
private _colors = [
    solar_60th_medScanner_colorName call _fnc_rgba,     // 0 info
    solar_60th_medScanner_colorInjured call _fnc_rgba,  // 1 warning
    solar_60th_medScanner_colorCritical call _fnc_rgba, // 2 critical
    solar_60th_medScanner_colorOK call _fnc_rgba        // 3 good
];
private _colorHeader = solar_60th_medScanner_colorHeader call _fnc_rgba;
private _colorDim = (solar_60th_medScanner_colorHeader select [0, 3]) + [0.6];

private _rows = [];
private _fnc_section = {
    if (_rows isNotEqualTo []) then {_rows pushBack ["", _colorDim]};
    _rows pushBack [toUpper _this, _colorHeader];
};
// [text, severity, right text]
private _fnc_add = {
    params ["_text", "_severity", ["_right", ""]];
    _rows pushBack ["  " + _text, _colors select _severity, _right, _colors select _severity];
};
// Worst severity for a value: [value, critical below, warning below, warning above, critical above]
private _fnc_range = {
    params ["_value", "_critLow", "_warnLow", "_warnHigh", "_critHigh"];
    switch (true) do {
        case (_value < _critLow || {_value > _critHigh}): {2};
        case (_value < _warnLow || {_value > _warnHigh}): {1};
        default {3};
    };
};

private _partNames = ["Head", "Torso", "Left Arm", "Right Arm", "Left Leg", "Right Leg"];
private _partKeys = ["head", "body", "leftarm", "rightarm", "leftleg", "rightleg"];

// Status
"Status" call _fnc_section;
if (!alive _unit) exitWith {
    ["Killed in action", 2] call _fnc_add;
    _rows
};

private _arrest = _unit getVariable ["ace_medical_inCardiacArrest", false];
if (_unit getVariable ["ACE_isUnconscious", false]) then {
    ["Unconscious", 2] call _fnc_add;
} else {
    ["Conscious", 3] call _fnc_add;
};
if (_arrest) then {
    private _rhythm = _unit getVariable ["kat_circulation_cardiacArrestType", 0];
    private _rhythmName = ["", "Asystole", "PEA", "V-Fib (shockable)", "V-Tach (shockable)"] param [_rhythm, ""];
    ["Cardiac arrest", 2, _rhythmName] call _fnc_add;
};
private _cprProvider = _unit getVariable ["ace_medical_CPR_provider", objNull];
if (!isNull _cprProvider) then {
    ["CPR in progress", 1, name _cprProvider] call _fnc_add;
};
private _triage = _unit getVariable ["ace_medical_triageLevel", 0];
if (_triage > 0) then {
    ["Triage card", [3, 1, 2, 0] select (_triage - 1), ["Minimal", "Delayed", "Immediate", "Deceased"] select (_triage - 1)] call _fnc_add;
};
if (_kat) then {
    if (_unit getVariable ["kat_airway_recovery", false]) then {["Recovery position", 0] call _fnc_add};
    if (_unit getVariable ["kat_surgery_sedated", false]) then {["Sedated", 0] call _fnc_add};
};

// Airway (KAT)
if (_kat) then {
    "Airway" call _fnc_section;
    private _clear = true;
    if (_unit getVariable ["kat_airway_obstruction", false]) then {
        ["Airway obstructed", 2, "Tongue / soft tissue"] call _fnc_add;
        _clear = false;
    };
    if (_unit getVariable ["kat_airway_occluded", false]) then {
        ["Airway occluded", 2, "Needs suction"] call _fnc_add;
        _clear = false;
    };
    if (_unit getVariable ["kat_airway_overstretch", false]) then {
        ["Head tilted back", 3] call _fnc_add;
    };
    if (_unit getVariable ["kat_airway_airway", false]) then {
        private _item = _unit getVariable ["kat_airway_airway_item", ""];
        ["Airway device in", 3, [_item, "Yes"] select (_item == "")] call _fnc_add;
    };
    if (_clear) then {["Airway clear", 3] call _fnc_add};
};

// Breathing
"Breathing" call _fnc_section;
private _bloodGas = _unit getVariable ["kat_circulation_bloodGas", [40, 90, 0.96, 24, 7.4, 37]];
private _spo2 = if (_kat) then {(_bloodGas select 2) * 100} else {_unit getVariable ["ace_medical_spo2", 97]};
["SpO2", [_spo2, 85, 93, 101, 101] call _fnc_range, format ["%1%2", round _spo2, "%"]] call _fnc_add;

if (_kat) then {
    private _breathRate = _unit getVariable ["kat_breathing_breathRate", 15];
    ["Respiratory rate", [_breathRate, 6, 10, 22, 30] call _fnc_range, format ["%1 /min", round _breathRate]] call _fnc_add;

    private _airwayStatus = _unit getVariable ["kat_breathing_airwayStatus", 100];
    if (_airwayStatus < 100) then {
        ["Lung function", [_airwayStatus, 50, 90, 101, 101] call _fnc_range, format ["%1%2", round _airwayStatus, "%"]] call _fnc_add;
    };
    if (_unit getVariable ["kat_breathing_tensionpneumothorax", false]) then {
        ["Tension pneumothorax", 2, "Needs decompression"] call _fnc_add;
    };
    if (_unit getVariable ["kat_breathing_hemopneumothorax", false]) then {
        ["Hemothorax", 2, "Needs drain"] call _fnc_add;
    };
    private _pneumothorax = _unit getVariable ["kat_breathing_pneumothorax", 0];
    if (_pneumothorax > 0) then {
        ["Pneumothorax", [1, 2] select (_pneumothorax >= 3), format ["Grade %1 / 4", _pneumothorax]] call _fnc_add;
    };
    if (_unit getVariable ["kat_breathing_deepPenetratingInjury", false]) then {
        ["Penetrating chest wound", 1] call _fnc_add;
    };
    if (_unit getVariable ["kat_breathing_activeChestSeal", false]) then {
        ["Chest seal", 3, "Applied"] call _fnc_add;
    };
    if (_unit getVariable ["kat_breathing_oxygenMaskActive", false]) then {
        ["Oxygen mask", 3, "On"] call _fnc_add;
    };
    if (_unit getVariable ["kat_breathing_nasalCannula", false]) then {
        ["Nasal cannula", 3, "On"] call _fnc_add;
    };
    if (_unit getVariable ["kat_breathing_pulseoximeter", false]) then {
        ["Pulse oximeter", 0, "Attached"] call _fnc_add;
    };
};

// Circulation
"Circulation" call _fnc_section;
private _heartRate = _unit getVariable ["ace_medical_heartRate", 80];
["Heart rate", [[_heartRate, 40, 50, 110, 140] call _fnc_range, 2] select _arrest, format ["%1 bpm", round _heartRate]] call _fnc_add;

(_unit getVariable ["ace_medical_bloodPressure", [80, 120]]) params ["_bpLow", "_bpHigh"];
["Blood pressure", [_bpHigh, 80, 100, 160, 190] call _fnc_range, format ["%1 / %2", round _bpHigh, round _bpLow]] call _fnc_add;

private _bloodVolume = _unit getVariable ["ace_medical_bloodVolume", 6];
private _bloodSeverity = switch (true) do {
    case (_bloodVolume < 4.2): {2};
    case (_bloodVolume < 5.1): {1};
    default {3};
};
["Blood volume", _bloodSeverity, format ["%1 L  (%2%3)", (round (_bloodVolume * 10)) / 10, round (_bloodVolume / 6 * 100), "%"]] call _fnc_add;

private _hemorrhage = _unit getVariable ["ace_medical_hemorrhage", 0];
if (_hemorrhage > 0) then {
    ["Hemorrhage", [1, 2] select (_hemorrhage >= 3), format ["Class %1", ["I", "II", "III", "IV"] select ((_hemorrhage - 1) min 3)]] call _fnc_add;
};
if ((_unit getVariable ["ace_medical_woundBleeding", 0]) > 0) then {
    ["External bleeding", 2, "Active"] call _fnc_add;
};

if (_kat) then {
    if ((_unit getVariable ["kat_circulation_internalBleeding", 0]) > 0) then {
        ["Internal bleeding", 2, "Needs surgery"] call _fnc_add;
    };
    private _effusion = _unit getVariable ["kat_circulation_effusion", 0];
    if (_effusion > 0) then {
        ["Cardiac tamponade", 2, format ["%1 mL", round _effusion]] call _fnc_add;
    };
    private _temperature = _unit getVariable ["kat_hypothermia_unitTemperature", 37];
    ["Body temperature", [_temperature, 33, 35.5, 38, 40] call _fnc_range, format ["%1 C", (round (_temperature * 10)) / 10]] call _fnc_add;
    private _pH = _bloodGas select 4;
    if (_pH < 7.35 || {_pH > 7.45}) then {
        ["Blood pH", [_pH, 7.2, 7.35, 7.45, 7.55] call _fnc_range, _pH toFixed 2] call _fnc_add;
    };
    if (_unit getVariable ["kat_pharma_kidneyFail", false]) then {
        ["Kidney failure", 2] call _fnc_add;
    };
    {
        if (_x > 0) then {
            ["Vascular access", 3, format ["%1  %2", ["IV", "IO"] select (_x == 1), _partNames select _forEachIndex]] call _fnc_add;
        };
    } forEach (_unit getVariable ["kat_pharma_IV", [0, 0, 0, 0, 0, 0]]);
};

// IV bags running: [volume remaining, type, body part, ...]
private _fluids = createHashMap;
{
    _x params ["_volume", "_type"];
    _fluids set [_type, (_fluids getOrDefault [_type, 0]) + _volume];
} forEach (_unit getVariable ["ace_medical_ivBags", []]);
{
    [format ["%1 IV", _x], 3, format ["%1 mL left", floor _y]] call _fnc_add;
} forEach _fluids;

// Pain and drugs
"Pain & Drugs" call _fnc_section;
private _pain = 0 max (((_unit getVariable ["ace_medical_pain", 0]) - (_unit getVariable ["ace_medical_painSuppress", 0])) min 1);
if (_pain > 0.05) then {
    ["Pain", [0, 1, 2] select ((parseNumber (_pain > 0.2)) + (parseNumber (_pain > 0.5))), format ["%1%2", round (_pain * 100), "%"]] call _fnc_add;
} else {
    ["No pain", 3] call _fnc_add;
};

// Medications in their system: [name, time given, time to max effect, time in system, ...]
private _drugs = createHashMap;
{
    _x params ["_name", "_given", "", "_duration"];
    private _left = _given + _duration - CBA_missionTime;
    if (_left > 0) then {
        (_drugs getOrDefault [_name, [0, 0]]) params ["_count", "_longest"];
        _drugs set [_name, [_count + 1, _longest max _left]];
    };
} forEach (_unit getVariable ["ace_medical_medications", []]);
if (count _drugs == 0) then {
    ["No drugs in system", 0] call _fnc_add;
} else {
    {
        _y params ["_count", "_left"];
        private _name = (_x regexReplace ["^kat_", ""]) regexReplace ["_", " "];
        [format ["%1%2", _name, ["", format ["  x%1", _count]] select (_count > 1)], 0, [_left] call solar_60th_fnc_medScannerTime] call _fnc_add;
    } forEach _drugs;
};

// Injuries, by body part
"Injuries" call _fnc_section;
private _openWounds = _unit getVariable ["ace_medical_openWounds", createHashMap];
private _bandaged = _unit getVariable ["ace_medical_bandagedWounds", createHashMap];
if !(_openWounds isEqualType createHashMap) then {_openWounds = createHashMap};
if !(_bandaged isEqualType createHashMap) then {_bandaged = createHashMap};

private _fractures = _unit getVariable ["ace_medical_fractures", [0, 0, 0, 0, 0, 0]];
private _tourniquets = _unit getVariable ["ace_medical_tourniquets", [0, 0, 0, 0, 0, 0]];
private _reboa = _unit getVariable ["kat_surgery_surgicalBlock", [0, 0, 0, 0, 0, 0]];
private _anyInjury = false;
{
    private _key = _partKeys select _forEachIndex;
    private _details = [];
    private _severity = 0;

    // Wounds: [class ID, amount, bleeding rate, damage]
    private _open = 0;
    private _bleeding = false;
    {
        _x params ["", "_amount", "_bleed"];
        if (_amount > 0) then {
            _open = _open + ceil _amount;
            if (_bleed > 0) then {_bleeding = true};
        };
    } forEach (_openWounds getOrDefault [_key, []]);
    private _bandagedCount = 0;
    {
        if ((_x select 1) > 0) then {_bandagedCount = _bandagedCount + ceil (_x select 1)};
    } forEach (_bandaged getOrDefault [_key, []]);

    if (_open > 0) then {
        _details pushBack format ["%1 open", _open];
        _severity = _severity max 1;
    };
    if (_bleeding) then {
        _details pushBack "BLEEDING";
        _severity = 2;
    };
    if (_bandagedCount > 0) then {
        _details pushBack format ["%1 bandaged", _bandagedCount];
    };
    switch (_fractures param [_forEachIndex, 0]) do {
        case 1: {_details pushBack "FRACTURE"; _severity = 2};
        case -1: {_details pushBack "splinted"};
    };
    private _tourniquet = _tourniquets param [_forEachIndex, 0];
    if (_tourniquet > 0) then {
        _details pushBack format ["TQ %1", [CBA_missionTime - _tourniquet] call solar_60th_fnc_medScannerTime];
        _severity = _severity max 1;
    };
    if ((_reboa param [_forEachIndex, 0]) != 0) then {
        _details pushBack "REBOA";
    };

    if (_details isNotEqualTo []) then {
        _anyInjury = true;
        [_x, _severity, _details joinString ", "] call _fnc_add;
    };
} forEach _partNames;

if (_kat && {({_x != 1} count (_unit getVariable ["kat_ophthalmology_eyeInjuries", [1, 1]])) > 0}) then {
    _anyInjury = true;
    ["Eye injury", 1] call _fnc_add;
};
if (!_anyInjury) then {
    ["No injuries", 3] call _fnc_add;
};

// Chemical exposure (KAT)
if (_kat) then {
    private _exposure = [];
    if (_unit getVariable ["kat_chemical_airPoisoning", false]) then {
        _exposure pushBack ["Toxic gas intoxication", 2, ""];
    };
    private _nerveAgent = _unit getVariable ["kat_chemical_nerveAgentExposure", ""];
    if (_nerveAgent != "") then {
        _exposure pushBack ["Nerve agent", 2, _nerveAgent];
    };
    private _contamination = _unit getVariable ["kat_chemical_chemicalContamination", ""];
    if (_contamination != "") then {
        _exposure pushBack ["Contaminated", 1, _contamination];
    };
    if (_exposure isNotEqualTo []) then {
        "Exposure" call _fnc_section;
        {_x call _fnc_add} forEach _exposure;
    };
};

_rows
