/*
 * Returns true if the unit is wearing the ARC Plates vest (or a vest that inherits from it).
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Has wrist rocket <BOOL>
 */
params ["_unit"];

private _vest = vest _unit;
_vest != "" && {_vest isKindOf ["solar_60th_Vest_ARC_Plates", configFile >> "CfgWeapons"]}
