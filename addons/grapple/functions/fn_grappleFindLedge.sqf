/*
 * Finds a ledge for a grapple hook from the surface it hit. Two cases:
 * - Hit a wall (or a corner): looks down from 6 m above the hit, just behind the wall face, for the lowest flat top
 *   with nothing past the edge above it. Windows along the way don't stop it.
 * - Hit a flat top (roof, ledge): walks back towards the shooter, up to 6 m, for the edge it hangs over.
 * The ledge needs room to crouch somewhere 0.6-1.5 m back from the edge, and the ground under the rope has to be
 * within the max height.
 *
 * Arguments:
 * 0: Hit position <ARRAY> (ASL)
 * 1: Surface normal <ARRAY>
 * 2: Shooter's eye position <ARRAY> (ASL), which side of the ledge they're on
 *
 * Return Value:
 * [Edge position (ASL), Outward direction (flat, away from the wall), Stand position (ASL), Ground height (ASL)],
 * or why there's no ledge <STRING>
 */
params ["_hitPos", "_normal", "_from"];

// Surfaces between two points, nearest first. Ropes and people don't count
private _cast = {
    params ["_start", "_end"];
    (lineIntersectsSurfaces [_start, _end, objNull, objNull, true, 10, "GEOM", "FIRE"]) select {
        private _obj = _x select 2;
        !(_obj isKindOf "CAManBase") && {!(_obj isKindOf "RopeSegment")} && {!(_obj isKindOf "StaticWeapon")}
    }
};
private _flat = {(_this select 2) >= 0.7};

if ((_normal select 2) < -0.3) exitWith {"Hit the underside"};

private _edge = [];
private _out = [];
private _reason = "No ledge";

if ((_normal select 2) < 0.7) then {
    // Wall. The lowest flat top behind the face, with the way over the edge clear. Looked for 0.15 m in first so a
    // thin parapet's top counts, then 0.4 m in for thicker walls
    _out = vectorNormalized [_normal select 0, _normal select 1, 0];
    {
        private _column = _hitPos vectorAdd (_out vectorMultiply -_x);
        private _tops = ([_column vectorAdd [0, 0, 6], _column vectorAdd [0, 0, -0.3]] call _cast) select {(_x select 1) call _flat};
        reverse _tops;
        {
            private _topZ = (_x select 0) select 2;
            private _over = [_hitPos select 0, _hitPos select 1, _topZ + 0.6];
            if (([_over vectorAdd (_out vectorMultiply 0.6), _over vectorAdd (_out vectorMultiply -0.5)] call _cast) isEqualTo []) exitWith {
                _edge = [_hitPos select 0, _hitPos select 1, _topZ] vectorAdd (_out vectorMultiply 0.05);
            };
        } forEach _tops;
        if (_edge isNotEqualTo []) exitWith {};
    } forEach [0.15, 0.4];
    if (_edge isEqualTo []) then {_reason = "No ledge within 6 m above"};
} else {
    // Flat top: walk towards the shooter until the floor drops away, that's the edge
    _out = vectorNormalized [(_from select 0) - (_hitPos select 0), (_from select 1) - (_hitPos select 1), 0];
    if (_out isEqualTo [0, 0, 0]) exitWith {};
    private _last = _hitPos;
    for "_s" from 0.25 to 6 step 0.25 do {
        private _p = _hitPos vectorAdd (_out vectorMultiply _s);
        private _floor = [[_p select 0, _p select 1, (_last select 2) + 0.5], [_p select 0, _p select 1, (_last select 2) - 1]] call _cast;
        if (_floor isEqualTo []) exitWith {
            _edge = _last;
        };
        _last = (_floor select 0) select 0;
    };
    if (_edge isEqualTo []) then {_reason = "No edge on that side"};
};

if (_edge isEqualTo []) exitWith {_reason};

// Room to crouch (1.5 m clear) on a floor somewhere 0.6-1.5 m back from the edge. Down to 1.2 m under the edge, for a
// roof behind a parapet
private _stand = [];
{
    private _p = _edge vectorAdd (_out vectorMultiply -_x);
    private _floor = ([_p vectorAdd [0, 0, 1.5], _p vectorAdd [0, 0, -1.2]] call _cast) select {(_x select 1) call _flat};
    if (_floor isNotEqualTo []) then {
        private _pos = (_floor select 0) select 0;
        if (([_pos vectorAdd [0, 0, 0.2], _pos vectorAdd [0, 0, 1.5]] call _cast) isEqualTo []) exitWith {_stand = _pos};
    };
    if (_stand isNotEqualTo []) exitWith {};
} forEach [0.6, 1, 1.5];
if (_stand isEqualTo []) exitWith {"No room to stand on the ledge"};

// Ground under the rope, where the climber hangs off the wall
private _maxHeight = missionNamespace getVariable ["solar_60th_grapple_maxHeight", 25];
private _base = _edge vectorAdd (_out vectorMultiply 0.5);
private _ground = [_base vectorAdd [0, 0, -0.3], _base vectorAdd [0, 0, -(_maxHeight + 0.5)]] call _cast;
if (_ground isEqualTo []) exitWith {format ["Higher than %1 m", round _maxHeight]};
private _groundZ = ((_ground select 0) select 0) select 2;
if ((_edge select 2) - _groundZ < 1.5) exitWith {"Too low to need a rope"};

[_edge, _out, _stand, _groundZ]
