/*
 * FiredBIS, tracks solar_60th_grapple rounds. Shooter only so we only get one rope.
 */
params ["_unit", "", "", "", "_ammo", "", "_projectile"];

if (!local _unit || {isNull _projectile}) exitWith {};
if (getNumber (configFile >> "CfgAmmo" >> _ammo >> "solar_60th_grapple") != 1) exitWith {};

[_unit, _projectile] call solar_60th_fnc_grappleTrack;
