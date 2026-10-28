/*
 * Loads a free rocket the first time the unit puts on the ARC vest.
 * Only once per life, so taking the vest off and on again doesn't give extra rockets. Respawning resets it.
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
