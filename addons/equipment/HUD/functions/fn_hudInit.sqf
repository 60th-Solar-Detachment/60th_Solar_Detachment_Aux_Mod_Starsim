/*
 * Starts the 60th HUD loops and registers its keybinds. Runs on postInit.
 * The keybinds have no default key, players can bind them under Controls > Addon Options > 60th Solar Detachment.
 */
if (!hasInterface) exitWith {};

solar_60th_hud_hidden = false;
solar_60th_hud_nextUpdate = 0;
solar_60th_hud_frame = createHashMap;
solar_60th_hud_camTarget = objNull;
solar_60th_hud_camViewMode = 0;
solar_60th_hud_camStatus = "NO FEED";
solar_60th_hud_cam = [];

[
    "60th Solar Detachment",
    "solar_60th_hud_toggle",
    ["Toggle HUD", "Shows or hides the 60th HUD (compass, squad radar, weapon panel, camera feed)"],
    {
        solar_60th_hud_hidden = !solar_60th_hud_hidden;
        solar_60th_hud_nextUpdate = 0; // refresh straight away
        true
    },
    ""
] call CBA_fnc_addKeybind;

[
    "60th Solar Detachment",
    "solar_60th_hud_cams",
    ["Squad Cameras", "Pick a squad member to watch their helmet cam, with a live preview. Close it to keep their feed on your HUD. Press again to close"],
    {
        call solar_60th_fnc_hudCamOpen
    },
    ""
] call CBA_fnc_addKeybind;

// Every frame: the panels refresh 5 times a second, the compass and radar blips every frame
[{
    if (diag_tickTime >= solar_60th_hud_nextUpdate) then {
        solar_60th_hud_nextUpdate = diag_tickTime + 0.2;
        call solar_60th_fnc_hudUpdate;
    };
    call solar_60th_fnc_hudFrame;
}, 0] call CBA_fnc_addPerFrameHandler;
