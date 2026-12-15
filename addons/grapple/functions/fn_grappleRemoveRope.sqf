/*
 * Server. Removes a rope, anyone on it drops off.
 *
 * Arguments:
 * 0: Anchor <OBJECT>
 */
if (!isServer) exitWith {};

params ["_anchor"];

if (isNull _anchor) exitWith {};

ropeDestroy (_anchor getVariable ["solar_60th_grapple_rope", objNull]);
deleteVehicle _anchor;

solar_60th_grapple_anchors = (missionNamespace getVariable ["solar_60th_grapple_anchors", []]) select {!isNull _x && {_x != _anchor}};
publicVariable "solar_60th_grapple_anchors";
