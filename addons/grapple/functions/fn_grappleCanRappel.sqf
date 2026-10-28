/*
 * Whether Rappel Down should show: on foot, not on a rope, no grapple rope to climb down here (that one shows
 * instead), and an edge to rappel from (a quick 8 direction check). Rechecked every half second, the action menu
 * asks every frame.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Can rappel <BOOL>
 */
params ["_unit"];

if (!isNull objectParent _unit || {!isNull (_unit getVariable ["solar_60th_grapple_climbing", objNull])}) exitWith {false};

private _check = _unit getVariable ["solar_60th_grapple_rappelCheck", [-1, false]];
if (time > (_check select 0) + 0.5) then {
    private _can = isNull ([_unit, true] call solar_60th_fnc_grappleNearestRope)
        && {([_unit, 8] call solar_60th_fnc_grappleFindRappel) isNotEqualTo []};
    _check = [time, _can];
    _unit setVariable ["solar_60th_grapple_rappelCheck", _check];
};

_check select 1
