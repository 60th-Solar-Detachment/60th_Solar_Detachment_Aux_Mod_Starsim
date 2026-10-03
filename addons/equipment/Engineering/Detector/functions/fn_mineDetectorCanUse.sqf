/*
 * Whether a unit can use the mine detector: it's built into the engineer helmets, so they need to be wearing a helmet
 * with solar_60th_mineDetector = 1 (uniform\Headgear: ARC Engineer and Engineer). Customs inheriting from them work too.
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
