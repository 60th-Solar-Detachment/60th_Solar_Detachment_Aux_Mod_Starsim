/*
 * Finds an edge the unit can rappel down from where they stand: at least 4 m up, a drop within 1.5 m, nothing in
 * the way going over it at chest height, and the same ledge checks as a grapple hook (fn_grappleFindLedge).
 * Tries the way they're facing first, then further round either side.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 * 1: Directions to try <NUMBER> (default: 16, fewer for a quick check)
 *
 * Return Value:
 * Ledge, as fn_grappleFindLedge returns it, or [] when there's nowhere to rappel
 */
params ["_unit", ["_count", 16]];

if (!isNull objectParent _unit || {((ASLToAGL getPosASL _unit) select 2) < 4}) exitWith {[]};

private _pos = getPosASL _unit;
private _step = 360 / _count;
private _facing = getDir _unit;
private _result = [];

// Facing first, then 1 step left and right, 2 steps, ...
for "_i" from 0 to _count - 1 do {
    private _angle = _facing + (ceil (_i / 2)) * _step * ([1, -1] select (_i % 2 == 1));
    private _dir = [sin _angle, cos _angle, 0];

    // A drop 1.5 m that way (nothing within 5 m below), and a clear way out over it
    private _probe = _pos vectorAdd (_dir vectorMultiply 1.5) vectorAdd [0, 0, 1.5];
    if ((lineIntersectsSurfaces [_probe, _probe vectorAdd [0, 0, -5], _unit, objNull, true, 1]) isEqualTo []) then {
        private _chest = _pos vectorAdd [0, 0, 1.5];
        if ((lineIntersectsSurfaces [_chest, _chest vectorAdd (_dir vectorMultiply 4), _unit, objNull, true, 1, "FIRE", "NONE"]) isEqualTo []) then {
            private _ledge = [_pos, [0, 0, 1], _pos vectorAdd (_dir vectorMultiply 10)] call solar_60th_fnc_grappleFindLedge;
            if (_ledge isEqualType []) then {_result = _ledge};
        };
    };
    if (_result isNotEqualTo []) exitWith {};
};

_result
