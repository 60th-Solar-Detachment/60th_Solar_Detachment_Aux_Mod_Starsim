/*
 * True if the unit has the ARC vest (or a child of it) on.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Has wrist rocket <BOOL>
 */
params ["_unit"];

private _vest = vest _unit;
_vest != "" && {_vest isKindOf ["solar_60th_Vest_ARC", configFile >> "CfgWeapons"]}
