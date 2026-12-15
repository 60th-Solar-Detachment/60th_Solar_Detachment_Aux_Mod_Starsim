/*
 * Needs a helmet with solar_60th_mineDetector = 1 (engineer helmets and customs based on them)
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * [can use, reason if not] <ARRAY>
 */
params ["_unit"];

[
    getNumber (configFile >> "CfgWeapons" >> headgear _unit >> "solar_60th_mineDetector") == 1,
    "You need an engineer helmet"
]
