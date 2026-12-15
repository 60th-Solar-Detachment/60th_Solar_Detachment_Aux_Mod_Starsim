/*
 * Needs a helmet with solar_60th_hud = 1 (all our helmets, customs inherit it)
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Can use the HUD <BOOL>
 */
params ["_unit"];

getNumber (configFile >> "CfgWeapons" >> headgear _unit >> "solar_60th_hud") == 1
