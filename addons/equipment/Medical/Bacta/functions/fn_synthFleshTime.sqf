/*
 * Author: Caleb
 * SynthFlesh time, 2s per bandaged wound (matches fn_synthFleshProgress).
 *
 * Arguments:
 * 0: Medic <OBJECT>
 * 1: Patient <OBJECT>
 * 2: Body Part <STRING>
 *
 * Return Value:
 * Treatment time in seconds <NUMBER>
 */

params ["", "_patient", "_bodyPart"];

count ((_patient getVariable ["ace_medical_bandagedWounds", createHashMap]) getOrDefault [_bodyPart, []]) * 2
