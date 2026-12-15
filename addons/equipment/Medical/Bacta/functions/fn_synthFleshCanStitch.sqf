/*
 * Author: Caleb (from the Celxstial Studios Medical Mod)
 * SynthFlesh condition. ACE's canStitch without the suture check, so it never needs sutures.
 *
 * Arguments:
 * 0: Medic <OBJECT>
 * 1: Patient <OBJECT>
 * 2: Body Part <STRING>
 *
 * Return Value:
 * Can stitch <BOOL>
 */

params ["_medic", "_patient", "_bodyPart"];

// A wound that is still bleeding has to be bandaged first
private _isBleeding = false;
{
    _x params ["", "_amountOf", "_bleedingRate"];
    _isBleeding = _amountOf > 0 && {_bleedingRate > 0};
    if (_isBleeding) then {break};
} forEach ((_patient getVariable ["ace_medical_openWounds", createHashMap]) getOrDefault [_bodyPart, []]);

!_isBleeding && {((_patient getVariable ["ace_medical_bandagedWounds", createHashMap]) getOrDefault [_bodyPart, []]) isNotEqualTo []}
