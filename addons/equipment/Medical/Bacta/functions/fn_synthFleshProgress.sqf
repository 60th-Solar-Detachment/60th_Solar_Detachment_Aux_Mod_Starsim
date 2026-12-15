/*
 * Author: Caleb (from the Celxstial Studios Medical Mod)
 * SynthFlesh progress. Seals a wound every 2s, ACE's surgicalKitProgress minus the sutures.
 *
 * Arguments:
 * 0: Arguments <ARRAY>
 *   0: Medic <OBJECT>
 *   1: Patient <OBJECT>
 *   2: Body Part <STRING>
 * 1: Elapsed Time <NUMBER>
 * 2: Total Time <NUMBER>
 *
 * Return Value:
 * Keep going <BOOL>
 */

params ["_args", "_elapsedTime", "_totalTime"];
_args params ["_medic", "_patient", "_bodyPart"];

private _bandagedWoundsOnPart = (_patient getVariable ["ace_medical_bandagedWounds", createHashMap]) getOrDefault [_bodyPart, []];

// Nothing left to seal
if (_bandagedWoundsOnPart isEqualTo []) exitWith {false};

// Not time for the next wound yet
if (_totalTime - _elapsedTime > ([_patient, _patient, _bodyPart] call solar_60th_fnc_synthFleshTime) - 2) exitWith {true};

[_patient, _bodyPart] call ace_medical_treatment_fnc_stitchWound
