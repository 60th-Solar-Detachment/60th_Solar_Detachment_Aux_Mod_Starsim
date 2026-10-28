/*
 * Unloads the wrist launcher and gives the round back. Drops it on the ground if the inventory is full.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 */
params ["_unit"];

private _item = _unit getVariable ["solar_60th_wristRocket_round", "solar_60th_WristRocket_Ammo"];
_unit setVariable ["solar_60th_wristRocket_loaded", false];
[_unit, _item, true] call CBA_fnc_addItem;
[format ["%1 unloaded", getText (configFile >> "CfgWeapons" >> _item >> "solar_60th_wristRocket_name")]] call ace_common_fnc_displayTextStructured;
