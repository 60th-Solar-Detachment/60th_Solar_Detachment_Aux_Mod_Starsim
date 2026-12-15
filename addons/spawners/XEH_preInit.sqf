/*
 * Vehicle spawner settings (server side)
 */
private _category = ["60th Solar Detachment", "Vehicle Spawners"];

[
    "solar_60th_spawner_cooldown", "SLIDER",
    ["Cooldown", "Seconds a terminal waits after spawning a vehicle before it can spawn another."],
    _category, [0, 600, 30, 0], 1
] call CBA_fnc_addSetting;

[
    "solar_60th_spawner_maxVehicles", "SLIDER",
    ["Vehicles Per Terminal", "How many vehicles from one terminal can be alive at once. 0 for no limit."],
    _category, [0, 30, 6, 0], 1
] call CBA_fnc_addSetting;

[
    "solar_60th_spawner_padRadius", "SLIDER",
    ["Pad Search Radius", "A terminal with no pads synced to it in Eden uses spawn pads of its kind within this many metres (Zeus placed pads)."],
    _category, [25, 1000, 150, 0], 1
] call CBA_fnc_addSetting;
