/*
 * Adds the grapple rope actions to the scroll wheel menu, alongside the ACE self-interactions. Runs on postInit, and
 * again on each new player unit (respawn, Zeus remote control), once per unit.
 */
if (!hasInterface) exitWith {};

["unit", {
    params ["_unit"];

    if (_unit getVariable ["solar_60th_grapple_actionsAdded", false]) exitWith {};
    _unit setVariable ["solar_60th_grapple_actionsAdded", true];

    _unit addAction [
        "<t color='#D9852B'>Climb Grapple Rope</t>",
        {
            params ["_unit"];
            [_unit, [_unit, false] call solar_60th_fnc_grappleNearestRope, false] call solar_60th_fnc_grappleClimb;
        },
        nil, 6, true, true, "",
        "_target == _this && {isNull objectParent _this} && {isNull (_this getVariable ['solar_60th_grapple_climbing', objNull])} && {!isNull ([_this, false] call solar_60th_fnc_grappleNearestRope)}"
    ];

    _unit addAction [
        "<t color='#D9852B'>Climb Down Grapple Rope</t>",
        {
            params ["_unit"];
            [_unit, [_unit, true] call solar_60th_fnc_grappleNearestRope, true] call solar_60th_fnc_grappleClimb;
        },
        nil, 6, true, true, "",
        "_target == _this && {isNull objectParent _this} && {isNull (_this getVariable ['solar_60th_grapple_climbing', objNull])} && {!isNull ([_this, true] call solar_60th_fnc_grappleNearestRope)}"
    ];

    // From any ledge, no grapple needed. The full 16 direction search, facing first
    _unit addAction [
        "<t color='#D9852B'>Rappel Down</t>",
        {
            params ["_unit"];
            private _ledge = [_unit] call solar_60th_fnc_grappleFindRappel;
            if (_ledge isEqualTo []) exitWith {["Nowhere to rappel from here"] call ace_common_fnc_displayTextStructured};
            [_unit, objNull, true, _ledge] call solar_60th_fnc_grappleClimb;
        },
        nil, 6, true, true, "",
        "_target == _this && {[_this] call solar_60th_fnc_grappleCanRappel}"
    ];

    _unit addAction [
        "<t color='#D9852B'>Let Go of Rope</t>",
        {
            params ["_unit"];
            _unit setVariable ["solar_60th_grapple_letGo", true];
        },
        nil, 6, true, true, "",
        "_target == _this && {!isNull (_this getVariable ['solar_60th_grapple_climbing', objNull])}"
    ];

    _unit addAction [
        "<t color='#D9852B'>Pull Down Grapple Rope</t>",
        {
            params ["_unit"];
            private _rope = [_unit, false] call solar_60th_fnc_grappleNearestRope;
            if (isNull _rope) then {_rope = [_unit, true] call solar_60th_fnc_grappleNearestRope};
            [_rope] remoteExecCall ["solar_60th_fnc_grappleRemoveRope", 2];
        },
        nil, 1, false, true, "",
        "_target == _this && {isNull objectParent _this} && {isNull (_this getVariable ['solar_60th_grapple_climbing', objNull])} && {!isNull ([_this, false] call solar_60th_fnc_grappleNearestRope) || {!isNull ([_this, true] call solar_60th_fnc_grappleNearestRope)}}"
    ];
}, true] call CBA_fnc_addPlayerEventHandler;
