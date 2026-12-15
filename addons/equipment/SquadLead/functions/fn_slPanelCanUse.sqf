/*
 * Needs a helmet with solar_60th_slPanel = 1 (Dawn, Atlas)
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Can use the panel <BOOL>
 */
params ["_unit"];

getNumber (configFile >> "CfgWeapons" >> headgear _unit >> "solar_60th_slPanel") == 1
