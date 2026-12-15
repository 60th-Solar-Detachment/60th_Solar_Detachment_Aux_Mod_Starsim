/*
 * Author: Caleb (from the Celxstial Studios Medical Mod)
 * Bandages every bleeding wound on the body part. Goes through ACE's bandaging so reopening still works.
 *
 * Arguments:
 * 0: Patient <OBJECT>
 * 1: Body Part <STRING>
 * 2: Treatment <STRING>
 * 3: Bandage effectiveness coefficient <NUMBER> (default: 1)
 *
 * Return Value:
 * None
 */

params ["_patient", "_bodyPart", "_bandage", ["_bandageEffectiveness", 1]];
_bodyPart = toLowerANSI _bodyPart;

// Capped so a wound ACE refuses to treat can't loop forever
for "_i" from 1 to 50 do {
    private _wounds = (_patient getVariable ["ace_medical_openWounds", createHashMap]) getOrDefault [_bodyPart, []];

    // Same check ACE uses: only bleeding wounds can be bandaged
    if (_wounds findIf {(_x select 1) * (_x select 2) > 0} == -1) exitWith {};

    [_patient, _bodyPart, _bandage, _bandageEffectiveness] call ace_medical_treatment_fnc_bandageLocal;
};
