/*
 * Scanner tier. Needs a medic helmet, ACE perms pick the tier:
 *   0: none
 *   1: basic     medic
 *   2: advanced  doctor
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Tier <NUMBER>
 */
params ["_unit"];

if (getNumber (configFile >> "CfgWeapons" >> headgear _unit >> "solar_60th_medScanner") != 1) exitWith {0};

((_unit getVariable ["ace_medical_medicClass", parseNumber (_unit getUnitTrait "medic")]) min 2) max 0
