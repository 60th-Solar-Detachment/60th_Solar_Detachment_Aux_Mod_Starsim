/*
 * Registers the CBA keybinds for firing and reloading the wrist rocket and the auto-load check. Runs on postInit.
 * Default keys are Ctrl+R to fire and Ctrl+Shift+R to reload, players can rebind them under
 * Controls > Addon Options > 60th Solar Detachment.
 */
if (!hasInterface) exitWith {};

// Auto-load when the ARC vest goes on (also runs straight away for the starting loadout)
["loadout", {
    params ["_unit"];
    [_unit] call solar_60th_fnc_wristRocketAutoLoad;
}, true] call CBA_fnc_addPlayerEventHandler;

// Arma carries a unit's variables over to its respawned body, so without this the free rocket was once per mission,
// not once per life, and a rocket loaded when you died came back with you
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

        // Let the key through to other binds when the wrist rocket isn't usable
        if !([_unit] call solar_60th_fnc_hasWristRocket) exitWith {false};
        if (!alive _unit || {!isNull objectParent _unit} || {_unit getVariable ["ACE_isUnconscious", false]}) exitWith {false};

        [_unit] call solar_60th_fnc_wristRocketFire;
        true
    },
    "",
    [0x13, [false, true, false]] // Ctrl+R
] call CBA_fnc_addKeybind;

// Same as the ACE self-interaction > Equipment load actions (3 s bar), and swaps round type while loaded
[
    "60th Solar Detachment",
    "solar_60th_wristRocket_reload",
    ["Reload / Swap Wrist Launcher", "Loads a round from your inventory, or swaps to the next kind you carry, like the grapple hook (ARC vest only)"],
    {
        private _unit = call CBA_fnc_currentUnit;

        // Let the key through to other binds when the wrist rocket isn't usable
        if !([_unit] call solar_60th_fnc_hasWristRocket) exitWith {false};
        if (!alive _unit || {!isNull objectParent _unit} || {_unit getVariable ["ACE_isUnconscious", false]}) exitWith {false};

        [_unit] call solar_60th_fnc_wristRocketReload;
        true
    },
    "",
    [0x13, [true, true, false]] // Ctrl+Shift+R
] call CBA_fnc_addKeybind;
