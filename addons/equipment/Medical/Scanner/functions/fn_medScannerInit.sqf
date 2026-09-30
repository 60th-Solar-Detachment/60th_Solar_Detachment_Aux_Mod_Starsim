/*
 * Starts the Med Scanner HUD loop and registers the show/hide keybind. Runs on postInit.
 * The keybind has no default key, players can bind it under Controls > Addon Options > 60th Solar Detachment.
 */
if (!hasInterface) exitWith {};

solar_60th_medScanner_hidden = false;
solar_60th_medScanner_nextUpdate = 0;

[
    "60th Solar Detachment",
    "solar_60th_medScanner_toggle",
    ["Toggle Med Scanner HUD", "Shows or hides the squad medical panel while wearing a Med Scanner"],
    {
        solar_60th_medScanner_hidden = !solar_60th_medScanner_hidden;
        solar_60th_medScanner_nextUpdate = 0; // refresh straight away
        true
    },
    ""
] call CBA_fnc_addKeybind;

// Checked every frame but only refreshes at the interval set in the addon options
[{
    if (diag_tickTime < solar_60th_medScanner_nextUpdate) exitWith {};
    solar_60th_medScanner_nextUpdate = diag_tickTime + solar_60th_medScanner_interval;
    call solar_60th_fnc_medScannerUpdate;
}, 0] call CBA_fnc_addPerFrameHandler;
