/*
 * Registers the Squad Lead Panel keybind. Runs on postInit.
 * The keybind has no default key, players can bind it under Controls > Addon Options > 60th Solar Detachment.
 */
if (!hasInterface) exitWith {};

solar_60th_slPanel_section = 0; // 0 = Squad Status, 1 = Airborne Status
solar_60th_slPanel_next = 0;

[
    "60th Solar Detachment",
    "solar_60th_slPanel_open",
    ["Squad Lead Panel", "Squad leads with a squad lead helmet: squad ammo, launcher and medical status, and the airborne condition. Press again to close"],
    {
        call solar_60th_fnc_slPanelOpen
    },
    ""
] call CBA_fnc_addKeybind;
