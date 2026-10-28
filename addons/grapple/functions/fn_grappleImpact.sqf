/*
 * Where a grapple hook lands: if there's a ledge there, asks the server to hang the rope. Tells the shooter whether
 * it caught, and why not when it didn't.
 *
 * Arguments:
 * 0: Shooter <OBJECT>
 * 1: Position <ARRAY> (ASL)
 * 2: Surface normal, or the velocity at impact when the surface isn't known <ARRAY>
 * 3: Surface known <BOOL>
 */
params ["_unit", "_position", "_vector", "_known"];

if (isNull _unit) exitWith {};

private _hitPos = _position;
private _normal = _vector;

if (!_known) then {
    // The burst lands just short of the surface (or a little past). Look a metre either side along the flight path,
    // then all round if the shell had stopped or that missed
    _normal = [];
    private _dirs = [[1, 0, 0], [-1, 0, 0], [0, 1, 0], [0, -1, 0], [0, 0, -1], [0, 0, 1]];
    if (vectorMagnitude _vector > 0.1) then {_dirs = [vectorNormalized _vector] + _dirs};
    {
        private _surface = lineIntersectsSurfaces [_position vectorAdd (_x vectorMultiply -1), _position vectorAdd (_x vectorMultiply 1), objNull, objNull, true, 1, "GEOM", "FIRE"];
        if (_surface isNotEqualTo []) exitWith {
            _hitPos = (_surface select 0) select 0;
            _normal = (_surface select 0) select 1;
        };
    } forEach _dirs;
};

private _ledge = "Nothing to hook onto";
if (_normal isNotEqualTo []) then {
    _ledge = [_hitPos, _normal, eyePos _unit] call solar_60th_fnc_grappleFindLedge;
};

private _isPlayer = _unit == call CBA_fnc_currentUnit;
if (_ledge isEqualType "") exitWith {
    if (_isPlayer) then {[format ["Grapple didn't catch<br/>%1", _ledge]] call ace_common_fnc_displayTextStructured};
};

_ledge remoteExecCall ["solar_60th_fnc_grappleCreateRope", 2];
if (_isPlayer) then {["Grapple caught"] call ace_common_fnc_displayTextStructured};
