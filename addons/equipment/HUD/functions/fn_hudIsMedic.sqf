/*
 * Whether a unit sees who in the squad is down on the 60th HUD and in the Squad Cameras menu: they need to be an
 * ACE medic, or wearing a medic helmet (solar_60th_medScanner = 1). Everyone else sees downed members as normal.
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
