/*
 * Server. Hangs a rope from the ledge, hidden anchor at the edge holds the ledge info.
 * Removed after the lifetime setting once nobody's on it.
 *
 * Arguments:
 * 0: Edge position <ARRAY> (ASL)
 * 1: Outward direction <ARRAY>
 * 2: Stand position <ARRAY> (ASL)
 * 3: Ground height <NUMBER> (ASL)
 */
if (!isServer) exitWith {};

params ["_edge", "_out", "_stand", "_groundZ"];

// ropeCreate needs a vehicle, hidden locked static like AUR
private _anchor = createVehicle ["B_static_AA_F", [0, 0, 0], [], 0, "CAN_COLLIDE"];
_anchor hideObjectGlobal true;
_anchor allowDamage false;
_anchor lock 2;
_anchor setPosASL (_edge vectorAdd (_out vectorMultiply 0.1));
_anchor setVectorDir (_out vectorMultiply -1);

private _length = (_edge select 2) - _groundZ + 0.5;
private _rope = ropeCreate [_anchor, [0, 0, 0], _length];
_rope allowDamage false;

_anchor setVariable ["solar_60th_grapple_ledge", [_edge, _out, _stand, _groundZ], true];
_anchor setVariable ["solar_60th_grapple_rope", _rope];
_anchor setVariable ["solar_60th_grapple_ropeLength", _length];

solar_60th_grapple_anchors = (missionNamespace getVariable ["solar_60th_grapple_anchors", []]) select {!isNull _x};
solar_60th_grapple_anchors pushBack _anchor;
publicVariable "solar_60th_grapple_anchors";

// Lifetime, waiting for anyone still climbing
private _expire = time + (missionNamespace getVariable ["solar_60th_grapple_ropeLifetime", 120]);
[{
    params ["_anchor", "_expire"];
    isNull _anchor || {time > _expire && {allUnits findIf {_x getVariable ["solar_60th_grapple_climbing", objNull] == _anchor} < 0}}
}, {
    params ["_anchor"];
    [_anchor] call solar_60th_fnc_grappleRemoveRope;
}, [_anchor, _expire]] call CBA_fnc_waitUntilAndExecute;
