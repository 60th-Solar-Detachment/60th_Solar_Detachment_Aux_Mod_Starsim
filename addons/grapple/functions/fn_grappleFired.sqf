/*
 * CBA FiredBIS handler. Tracks grapple rounds (CfgAmmo solar_60th_grapple = 1) fired from any launcher.
 * Only on the shooter's machine, so the rope is hung once.
 */
params ["_unit", "", "", "", "_ammo", "", "_projectile"];

if (!local _unit || {isNull _projectile}) exitWith {};
if (getNumber (configFile >> "CfgAmmo" >> _ammo >> "solar_60th_grapple") != 1) exitWith {};

[_unit, _projectile] call solar_60th_fnc_grappleTrack;
