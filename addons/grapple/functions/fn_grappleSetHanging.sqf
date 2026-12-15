/*
 * Server. Hides the grapple rope while someone's climbing, shows it again after. 0.5s delay so the var has synced.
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
