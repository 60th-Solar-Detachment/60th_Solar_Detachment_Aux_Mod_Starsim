/*
 * Returns the grapple rope the unit can grab: from below (within 3 m of the rope, anywhere under the ledge), or at
 * the top (on the ledge within 3 m of the edge).
 *
 * Arguments:
 * 0: Unit <OBJECT>
 * 1: At the top <BOOL>
 *
 * Return Value:
 * Anchor <OBJECT>, objNull if none
 */
params ["_unit", "_atTop"];

private _pos = getPosASL _unit;
private _index = (missionNamespace getVariable ["solar_60th_grapple_anchors", []]) findIf {
    private _ledge = _x getVariable ["solar_60th_grapple_ledge", []];
    if (_ledge isEqualTo []) then {false} else {
        _ledge params ["_edge", "_out", "", "_groundZ"];
        if (_atTop) then {
            (_pos distance2D _edge) < 3 && {abs ((_pos select 2) - (_edge select 2)) < 1.5}
        } else {
            (_pos distance2D (_edge vectorAdd (_out vectorMultiply 0.5))) < 3
                && {(_pos select 2) > _groundZ - 1}
                && {(_pos select 2) < (_edge select 2) - 1.5}
        }
    }
};

if (_index < 0) then {objNull} else {solar_60th_grapple_anchors select _index}
