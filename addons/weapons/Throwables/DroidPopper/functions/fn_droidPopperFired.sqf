/*
 * Runs on the thrower's machine when a droid popper is thrown (CBA FiredBIS, filtered by muzzle).
 * When the grenade explodes, every B1 droid within the configured radius is destroyed.
 */
params ["_unit", "", "", "", "", "", "_projectile"];

if (!local _unit || {isNull _projectile}) exitWith {};

_projectile addEventHandler ["Explode", {
    params ["", "_position"];

    private _settings = configFile >> "solar_60th_DroidPopper_Settings";
    private _radius = getNumber (_settings >> "killRadius");
    private _targets = getArray (_settings >> "targets");

    {
        if (alive _x) then { _x setDamage 1; };
    // Explode gives ASL, nearEntities wants AGL (they only match where the ground is at sea level)
    } forEach ((ASLToAGL _position) nearEntities [_targets, _radius]);
}];
