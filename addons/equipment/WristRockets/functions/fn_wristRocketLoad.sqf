/*
 * Loads one Wrist Rocket Ammo from the unit's inventory into the wrist launcher, with a short progress bar.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 */
params ["_unit"];

[
    3,
    [_unit],
    {
        params ["_args"];
        _args params ["_unit"];

        // Re-check in case the ammo or vest was dropped while loading
        if !([_unit] call solar_60th_fnc_hasWristRocket) exitWith {};
        if !("solar_60th_WristRocket_Ammo" in (items _unit)) exitWith {};

        _unit removeItem "solar_60th_WristRocket_Ammo";
        _unit setVariable ["solar_60th_wristRocket_loaded", true];
        ["Wrist rocket loaded"] call ace_common_fnc_displayTextStructured;
    },
    {},
    "Loading wrist rocket..."
] call ace_common_fnc_progressBar;
