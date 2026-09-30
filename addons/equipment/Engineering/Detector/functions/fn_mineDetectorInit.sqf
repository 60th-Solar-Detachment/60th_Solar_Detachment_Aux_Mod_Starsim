/*
 * Starts the Mine Detector HUD loop and registers the toggle keybind. Runs on postInit.
 * The keybind has no default key, players can bind it under Controls > Addon Options > 60th Solar Detachment.
 */
if (!hasInterface) exitWith {};

solar_60th_mineDetector_active = false;
solar_60th_mineDetector_nextScan = 0;
solar_60th_mineDetector_nextUpdate = 0;
solar_60th_mineDetector_candidates = [];
solar_60th_mineDetector_contacts = createHashMap;

[
    "60th Solar Detachment",
    "solar_60th_mineDetector_toggle",
    ["Toggle Mine Detector", "Turns the mine detector HUD on or off. Needs a [60th] Mine Detector in your inventory"],
    {
        call solar_60th_fnc_mineDetectorToggle
    },
    ""
] call CBA_fnc_addKeybind;

// Checked every frame, refreshes 20 times a second while on (the scan inside runs twice a second)
[{
    if (!solar_60th_mineDetector_active && {isNull (uiNamespace getVariable ["solar_60th_mineDetector_display", displayNull])}) exitWith {};
    if (diag_tickTime < solar_60th_mineDetector_nextUpdate) exitWith {};
    solar_60th_mineDetector_nextUpdate = diag_tickTime + 0.05;
    call solar_60th_fnc_mineDetectorUpdate;
}, 0] call CBA_fnc_addPerFrameHandler;

