/*
 * Medical status of a unit, from ACE's medical variables (ACE shares these with every machine).
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * 0 = OK, 1 = Injured, 2 = Critical, 3 = KIA <NUMBER>
 */
params ["_unit"];

private _status = 0;

if (!alive _unit) then {
    _status = 3;
} else {
    if (_unit getVariable ["ACE_isUnconscious", false] || {_unit getVariable ["ace_medical_inCardiacArrest", false]}) then {
        _status = 2;
    } else {
        // Bleeding, lost over 15% blood (class II hemorrhage), an unsplinted broken limb, or a tourniquet on
        if (
            (_unit getVariable ["ace_medical_woundBleeding", 0]) > 0
            || {(_unit getVariable ["ace_medical_bloodVolume", 6]) < 5.1}
            || {1 in (_unit getVariable ["ace_medical_fractures", []])}
            || {((_unit getVariable ["ace_medical_tourniquets", []]) findIf {_x > 0}) != -1}
        ) then {
            _status = 1;
        };
    };
};

_status
