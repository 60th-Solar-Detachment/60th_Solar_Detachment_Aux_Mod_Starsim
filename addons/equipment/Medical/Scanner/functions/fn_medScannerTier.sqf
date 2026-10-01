/*
 * Which Med Scanner a unit gets. They need a medic helmet (solar_60th_medScanner = 1), and ACE medic permissions
 * decide the tier:
 *   0: none      not wearing a medic helmet, or not a medic
 *   1: basic     medic: field HUD (status, distance, blood, time down, bleeding, tourniquets, fractures), no scanner
 *   2: advanced  doctor: full HUD with vitals and KAT readings, and the full scanner interface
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
