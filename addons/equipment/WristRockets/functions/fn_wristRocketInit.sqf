/*
 * Registers the CBA keybind for firing the wrist rocket and the auto-load check. Runs on postInit.
 * Default key is Ctrl+R, players can rebind it under Controls > Addon Options > 60th Solar Detachment.
 */
if (!hasInterface) exitWith {};

// Auto-load when the ARC Plates vest goes on (also runs straight away for the starting loadout)
["loadout", {
    params ["_unit"];
    [_unit] call solar_60th_fnc_wristRocketAutoLoad;
}, true] call CBA_fnc_addPlayerEventHandler;

[
    "60th Solar Detachment",
    "solar_60th_wristRocket_fire",
    ["Fire Wrist Rocket", "Fires the loaded wrist rocket (ARC Plates vest only)"],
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
