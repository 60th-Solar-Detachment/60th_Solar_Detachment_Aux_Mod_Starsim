/*
 * postInit. Keybinds (Ctrl+R fire, Ctrl+Shift+R reload) and the auto-load handlers.
 */
if (!hasInterface) exitWith {};

// auto-load on vest equip, also fires for the starting loadout
["loadout", {
    params ["_unit"];
    [_unit] call solar_60th_fnc_wristRocketAutoLoad;
}, true] call CBA_fnc_addPlayerEventHandler;

// vars carry over on respawn, reset them so the free rocket is per life not per mission
["CAManBase", "Respawn", {
    params ["_unit"];
    if (!local _unit) exitWith {};
    _unit setVariable ["solar_60th_wristRocket_loaded", false];
    _unit setVariable ["solar_60th_wristRocket_round", "solar_60th_WristRocket_Ammo"];
    _unit setVariable ["solar_60th_wristRocket_autoLoaded", false];
    [_unit] call solar_60th_fnc_wristRocketAutoLoad;
}] call CBA_fnc_addClassEventHandler;

[
    "60th Solar Detachment",
    "solar_60th_wristRocket_fire",
    ["Fire Wrist Launcher", "Fires whatever the wrist launcher has loaded, rocket or grapple hook (ARC vest only)"],
    {
        private _unit = call CBA_fnc_currentUnit;

        // return false so the key still works for other binds
        if !([_unit] call solar_60th_fnc_hasWristRocket) exitWith {false};
        if (!alive _unit || {!isNull objectParent _unit} || {_unit getVariable ["ACE_isUnconscious", false]}) exitWith {false};

        [_unit] call solar_60th_fnc_wristRocketFire;
        true
    },
    "",
    [0x13, [false, true, false]] // Ctrl+R
] call CBA_fnc_addKeybind;

[
    "60th Solar Detachment",
    "solar_60th_wristRocket_reload",
    ["Reload / Swap Wrist Launcher", "Loads a round from your inventory, or swaps to the next kind you carry, like the grapple hook (ARC vest only)"],
    {
        private _unit = call CBA_fnc_currentUnit;

        if !([_unit] call solar_60th_fnc_hasWristRocket) exitWith {false};
        if (!alive _unit || {!isNull objectParent _unit} || {_unit getVariable ["ACE_isUnconscious", false]}) exitWith {false};

        [_unit] call solar_60th_fnc_wristRocketReload;
        true
    },
    "",
    [0x13, [true, true, false]] // Ctrl+Shift+R
] call CBA_fnc_addKeybind;
