/*
 * postInit. Panel keybind, unbound by default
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
