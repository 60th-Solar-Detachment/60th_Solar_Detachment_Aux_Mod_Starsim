/*
 * Whether a unit can use the mine detector: they need a [60th] Mine Detector in their inventory
 * (any item with solar_60th_mineDetector = 1).
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * [can use, reason if not] <ARRAY>
 */
params ["_unit"];

private _hasDetector = (items _unit) findIf {
    getNumber (configFile >> "CfgWeapons" >> _x >> "solar_60th_mineDetector") == 1
} != -1;

[_hasDetector, "You need a [60th] Mine Detector"]
