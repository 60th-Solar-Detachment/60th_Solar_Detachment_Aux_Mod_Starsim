/*
 * Free rocket the first time the ARC vest goes on. Once per life so you can't farm it by re-equipping.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 */
params ["_unit"];

if !([_unit] call solar_60th_fnc_hasWristRocket) exitWith {};
if (_unit getVariable ["solar_60th_wristRocket_autoLoaded", false]) exitWith {};

_unit setVariable ["solar_60th_wristRocket_autoLoaded", true];

if !(_unit getVariable ["solar_60th_wristRocket_loaded", false]) then {
    _unit setVariable ["solar_60th_wristRocket_round", "solar_60th_WristRocket_Ammo"];
    _unit setVariable ["solar_60th_wristRocket_loaded", true];
    ["Wrist rocket loaded"] call ace_common_fnc_displayTextStructured;
};
