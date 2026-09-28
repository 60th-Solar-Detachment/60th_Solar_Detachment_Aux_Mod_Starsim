/*
 * Unloads the wrist launcher and gives the ammo back. Drops it on the ground if the inventory is full.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 */
params ["_unit"];

_unit setVariable ["solar_60th_wristRocket_loaded", false];
[_unit, "solar_60th_WristRocket_Ammo", true] call CBA_fnc_addItem;
["Wrist rocket unloaded"] call ace_common_fnc_displayTextStructured;
