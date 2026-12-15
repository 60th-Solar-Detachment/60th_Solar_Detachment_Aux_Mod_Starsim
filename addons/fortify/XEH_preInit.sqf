/*
 * Fortify settings. Turn off Auto-Enable for joint ops etc.
 */
private _category = ["60th Solar Detachment", "Fortify"];

[
    "solar_60th_fortify_autoEnable", "CHECKBOX",
    ["Auto-Enable 60th Fortify", "Registers the 60th - Republic preset (unlimited budget) at mission start, no Fortify module needed. Skipped if the mission already set up Fortify for that side."],
    _category, true, 1
] call CBA_fnc_addSetting;

[
    "solar_60th_fortify_autoSide", "LIST",
    ["Auto-Enable Side", "Side that gets the 60th - Republic preset when Auto-Enable is on."],
    _category, [[0, 1, 2], ["BLUFOR", "OPFOR", "Independent"], 0], 1
] call CBA_fnc_addSetting;
