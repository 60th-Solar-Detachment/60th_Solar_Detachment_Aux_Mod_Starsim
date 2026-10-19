/*
 * The key a CBA keybind is bound to, as the player sees it (e.g. "Ctrl+R"), or "" if it isn't bound.
 *
 * Arguments:
 * 0: Keybind category <STRING>
 * 1: Keybind action <STRING>
 *
 * Return Value:
 * Key name <STRING>
 *
 * Example:
 * ["60th Solar Detachment", "solar_60th_wristRocket_fire"] call solar_60th_fnc_uiKeyName
 */
params ["_addon", "_action"];

private _keybind = [_addon, _action] call CBA_fnc_getKeybind;
if (isNil "_keybind") exitWith {""};

(_keybind select 5) params [["_key", -1], ["_modifiers", [false, false, false]]];
if (_key <= 0) exitWith {""};

[_key, _modifiers] call CBA_fnc_localizeKey
