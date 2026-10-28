/*
 * Grapple addon options, set by the server (Addon Options > 60th Solar Detachment > Grapple).
 */
private _category = ["60th Solar Detachment", "Grapple"];

[
    "solar_60th_grapple_ropeLifetime", "SLIDER",
    ["Rope Lifetime", "Seconds a grapple rope stays up before it's pulled down. A rope someone is still climbing waits for them."],
    _category, [30, 600, 120, 0], 1
] call CBA_fnc_addSetting;

[
    "solar_60th_grapple_maxHeight", "SLIDER",
    ["Max Rope Height", "Highest ledge, in metres above the ground, a grapple rope can reach."],
    _category, [5, 50, 25, 0], 1
] call CBA_fnc_addSetting;

[
    "solar_60th_grapple_climbSpeed", "SLIDER",
    ["Climb Speed", "Metres per second climbing up the rope. Sprint climbs faster, sliding down is quicker."],
    _category, [0.5, 4, 1.5, 1], 1
] call CBA_fnc_addSetting;
