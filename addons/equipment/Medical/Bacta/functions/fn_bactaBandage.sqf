/*
 * Author: Caleb (from the Celxstial Studios Medical Mod)
 * Bacta Bandage callback. Same as ACE's bandage callback, then sends it to wherever the patient is local.
 *
 * Arguments:
 * 0: Medic <OBJECT>
 * 1: Patient <OBJECT>
 * 2: Body Part <STRING>
 * 3: Treatment <STRING>
 * 7: Bandage effectiveness coefficient <NUMBER> (default: 1)
 *
 * Return Value:
 * None
 */

// same event as ACE so other mods still see it
_this set [7, _this param [7, 1]];
["ace_medical_treatment_bandaged", _this] call CBA_fnc_localEvent;

params ["_medic", "_patient", "_bodyPart", "_bandage", "", "", "", "_bandageEffectiveness"];

[_patient, "activity", "STR_ace_medical_treatment_Activity_bandagedPatient", [[_medic, false, true] call ace_common_fnc_getName]] call ace_medical_treatment_fnc_addToLog;

["solar_60th_bactaBandageLocal", [_patient, _bodyPart, _bandage, _bandageEffectiveness], _patient] call CBA_fnc_targetEvent;
