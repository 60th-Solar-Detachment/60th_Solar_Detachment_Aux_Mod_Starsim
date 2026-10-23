/*
 * Whether a unit can open the Squad Lead Panel: they need to be wearing a helmet with solar_60th_slPanel = 1
 * (Dawn's Airborne and Atlas's ARC helmets, uniform\Customs).
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Can use the panel <BOOL>
 */
params ["_unit"];

getNumber (configFile >> "CfgWeapons" >> headgear _unit >> "solar_60th_slPanel") == 1
