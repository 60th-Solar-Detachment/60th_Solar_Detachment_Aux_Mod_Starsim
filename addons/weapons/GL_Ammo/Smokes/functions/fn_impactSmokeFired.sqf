/*
 * CBA FiredBIS handler. For impact smoke rounds, spawns the round's smoke canister where the shell explodes.
 * Only UGL shots (weapon != muzzle) are looked at, and only on the shooter's machine so the smoke spawns once.
 */
params ["_unit", "_weapon", "_muzzle", "", "_ammo", "", "_projectile"];

if (_weapon == _muzzle || {!local _unit} || {isNull _projectile}) exitWith {};

private _smoke = getText (configFile >> "CfgAmmo" >> _ammo >> "solar_60th_impactSmoke");
if (_smoke == "") exitWith {};

_projectile setVariable ["solar_60th_impactSmoke", _smoke];
_projectile addEventHandler ["Explode", {
    params ["_projectile", "_position"];
    createVehicle [_projectile getVariable "solar_60th_impactSmoke", ASLToAGL _position, [], 0, "CAN_COLLIDE"];
}];
