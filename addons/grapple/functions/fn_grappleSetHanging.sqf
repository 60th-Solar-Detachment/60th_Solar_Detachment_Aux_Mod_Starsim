/*
 * Server: the grapple's hanging rope is down while anyone's climbing it (their own rope, from fn_grappleClimb, is
 * the one you see) and back up once no one is. Checked half a second later, so the climber's climbing variable has
 * arrived.
 *
 * Arguments:
 * 0: Anchor <OBJECT>
 */
if (!isServer) exitWith {};

[{
    params ["_anchor"];
    if (isNull _anchor) exitWith {};

    private _rope = _anchor getVariable ["solar_60th_grapple_rope", objNull];
    private _climbed = allUnits findIf {_x getVariable ["solar_60th_grapple_climbing", objNull] == _anchor} >= 0;

    if (_climbed) then {
        if (!isNull _rope) then {
            ropeDestroy _rope;
            _anchor setVariable ["solar_60th_grapple_rope", objNull];
        };
    } else {
        if (isNull _rope) then {
            _rope = ropeCreate [_anchor, [0, 0, 0], _anchor getVariable ["solar_60th_grapple_ropeLength", 10]];
            _rope allowDamage false;
            _anchor setVariable ["solar_60th_grapple_rope", _rope];
        };
    };
}, _this, 0.5] call CBA_fnc_waitAndExecute;
