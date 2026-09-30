/*
 * Status, vitals and a short list of what's wrong with a unit, for the HUD. Reads ACE's medical variables,
 * and KAT Advanced Medical's when it's loaded (airway, pneumothorax, rhythm, SpO2 from blood gas, temperature).
 * ACE and KAT sync vitals to other machines every 10-20 seconds, so numbers for other players can lag a little.
 * Status changes (unconscious, cardiac arrest, death) and injuries are instant.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * <HASHMAP>
 *   status:  0 = OK, 1 = Injured, 2 = Critical, 3 = KIA (see solar_60th_fnc_medScannerStatus)
 *   blood:   blood volume, 0-1
 *   hr:      heart rate
 *   spo2:    oxygen saturation, %
 *   flags:   what's wrong, most urgent first, e.g. ["VF", "CPR", "AIRWAY", "TENSION PTX", "BLEEDING", "TQ 3:42"]
 *   medic:   0 = not a medic, 1 = medic, 2 = doctor
 */
params ["_unit"];

private _kat = solar_60th_medScanner_kat;
private _status = [_unit] call solar_60th_fnc_medScannerStatus;
private _blood = (((_unit getVariable ["ace_medical_bloodVolume", 6]) / 6) min 1) max 0;
private _heartRate = _unit getVariable ["ace_medical_heartRate", 80];
private _spo2 = if (_kat) then {
    ((_unit getVariable ["kat_circulation_bloodGas", [40, 90, 0.96, 24, 7.4, 37]]) select 2) * 100
} else {
    _unit getVariable ["ace_medical_spo2", 97]
};
private _flags = [];

// Time down: when this machine first saw them go critical (solar_60th_medScanner_downSince, local only)
if (_status == 2) then {
    if ((_unit getVariable ["solar_60th_medScanner_downSince", -1]) < 0) then {
        _unit setVariable ["solar_60th_medScanner_downSince", CBA_missionTime];
    };
} else {
    _unit setVariable ["solar_60th_medScanner_downSince", -1];
};

if (_status != 3) then {
    if (_status == 2) then {
        private _rhythm = _unit getVariable ["kat_circulation_cardiacArrestType", 0];
        _flags pushBack (switch (true) do {
            case !(_unit getVariable ["ace_medical_inCardiacArrest", false]): {"UNCONSCIOUS"};
            case (_rhythm in [1, 2, 3, 4]): {["ASYSTOLE", "PEA", "VF", "VT"] select (_rhythm - 1)};
            default {"CARDIAC ARREST"};
        });
    };
    if (!isNull (_unit getVariable ["ace_medical_CPR_provider", objNull])) then {
        _flags pushBack "CPR";
    };

    if (_kat) then {
        if (_unit getVariable ["kat_airway_obstruction", false] || {_unit getVariable ["kat_airway_occluded", false]}) then {
            _flags pushBack "AIRWAY";
        };
        switch (true) do {
            case (_unit getVariable ["kat_breathing_tensionpneumothorax", false]): {_flags pushBack "TENSION PTX"};
            case (_unit getVariable ["kat_breathing_hemopneumothorax", false]): {_flags pushBack "HEMOTHORAX"};
            case ((_unit getVariable ["kat_breathing_pneumothorax", 0]) > 0): {_flags pushBack "PNEUMOTHORAX"};
        };
        if ((_unit getVariable ["kat_circulation_effusion", 0]) > 0) then {
            _flags pushBack "TAMPONADE";
        };
    };

    if ((_unit getVariable ["ace_medical_woundBleeding", 0]) > 0) then {
        _flags pushBack "BLEEDING";
    };
    if (_kat && {(_unit getVariable ["kat_circulation_internalBleeding", 0]) > 0}) then {
        _flags pushBack "INT BLEED";
    };

    // ACE stores the mission time each tourniquet went on, show the one that's been on longest
    private _tourniquets = (_unit getVariable ["ace_medical_tourniquets", []]) select {_x > 0};
    if (_tourniquets isNotEqualTo []) then {
        _flags pushBack format ["TQ %1", [CBA_missionTime - selectMin _tourniquets] call solar_60th_fnc_medScannerTime];
    };

    if (1 in (_unit getVariable ["ace_medical_fractures", []])) then {
        _flags pushBack "FRACTURE";
    };
    if (_kat && {(_unit getVariable ["kat_hypothermia_unitTemperature", 37]) < 35}) then {
        _flags pushBack "HYPOTHERMIC";
    };
};

createHashMapFromArray [
    ["status", _status],
    ["blood", _blood],
    ["hr", _heartRate],
    ["spo2", _spo2],
    ["flags", _flags],
    ["medic", _unit getVariable ["ace_medical_medicClass", parseNumber (_unit getUnitTrait "medic")]]
]
