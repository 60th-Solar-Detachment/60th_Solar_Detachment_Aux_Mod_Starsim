/*
 * Tracks a grapple projectile and tries to hang a rope where it lands. Shooter's machine only.
 * Uses HitPart for the exact surface, falls back to Explode (a frame later) since not every shell fires HitPart.
 *
 * Arguments:
 * 0: Shooter <OBJECT>
 * 1: Projectile <OBJECT>
 */
params ["_unit", "_projectile"];

// Shared by both handlers: [shooter, handled]
_projectile setVariable ["solar_60th_grapple_state", [_unit, false]];

_projectile addEventHandler ["HitPart", {
    params ["_projectile", "", "", "_position", "", "_normal"];
    private _state = _projectile getVariable ["solar_60th_grapple_state", []];
    if (_state isEqualTo [] || {_state select 1}) exitWith {};
    _state set [1, true];
    [_state select 0, _position, _normal, true] call solar_60th_fnc_grappleImpact;
}];

_projectile addEventHandler ["Explode", {
    params ["_projectile", "_position", "_velocity"];
    private _state = _projectile getVariable ["solar_60th_grapple_state", []];
    if (_state isEqualTo []) exitWith {};
    [{
        params ["_state", "_position", "_velocity"];
        if (_state select 1) exitWith {};
        _state set [1, true];
        [_state select 0, _position, _velocity, false] call solar_60th_fnc_grappleImpact;
    }, [_state, _position, _velocity]] call CBA_fnc_execNextFrame;
}];
