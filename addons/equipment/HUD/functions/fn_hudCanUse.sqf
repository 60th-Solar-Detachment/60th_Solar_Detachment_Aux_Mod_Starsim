/*
 * Whether a unit gets the 60th HUD and the Squad Cameras menu: they need to be wearing a helmet with
 * solar_60th_hud = 1. For now only the [60th] Clone Airborne Helmet (Dev) has it, while the HUD is being tested.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Can use the HUD <BOOL>
 */
params ["_unit"];

getNumber (configFile >> "CfgWeapons" >> headgear _unit >> "solar_60th_hud") == 1
