/*
 * Only medics see who's down. ACE medic or a medic helmet (solar_60th_medScanner = 1).
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Is a medic <BOOL>
 */
params ["_unit"];

getNumber (configFile >> "CfgWeapons" >> headgear _unit >> "solar_60th_medScanner") == 1
|| {(_unit getVariable ["ace_medical_medicClass", parseNumber (_unit getUnitTrait "medic")]) > 0}
