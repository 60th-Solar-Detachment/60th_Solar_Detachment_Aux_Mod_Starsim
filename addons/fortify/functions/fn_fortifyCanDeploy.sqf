/*
 * ACE Fortify deploy handler, run when the player clicks to place an object. Blocks logistics objects away from a
 * logistics vehicle (the menu can be opened by the vehicle and the object carried off, or Ctrl held to keep placing).
 * When allowed, sets ACE's build time to the object's own time for this placement: ACE reads timeMin and
 * timeCostCoefficient right after the handlers in the same frame, so they're overridden locally and put back next frame.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 * 1: Object being placed <OBJECT>
 *
 * Return Value:
 * Allowed <BOOL>
 */
params ["_unit", "_object"];

private _type = typeOf _object;
private _objects = missionNamespace getVariable [format ["ace_fortify_Objects_%1", side group _unit], []];
private _index = _objects findIf {(_x select 0) == _type};
private _category = if (_index == -1) then {""} else {(_objects select _index) param [2, ""]};

if (_category in solar_60th_fortify_logisticsCategories && {!([_unit] call solar_60th_fnc_fortifyNearLogistics)}) exitWith {
    [format ["Must be within %1m of a logistics vehicle", solar_60th_fortify_logisticsRadius]] call ace_common_fnc_displayTextStructured;
    false
};

private _time = (solar_60th_fortify_objects getOrDefault [toLower _type, []]) param [0, -1];
if (_time >= 0) then {
    if (isNil "solar_60th_fortify_timeRestore") then {
        solar_60th_fortify_timeRestore = [ace_fortify_timeMin, ace_fortify_timeCostCoefficient];
        [{
            solar_60th_fortify_timeRestore params ["_timeMin", "_timeCostCoefficient"];
            ace_fortify_timeMin = _timeMin;
            ace_fortify_timeCostCoefficient = _timeCostCoefficient;
            solar_60th_fortify_timeRestore = nil;
        }] call CBA_fnc_execNextFrame;
    };
    ace_fortify_timeMin = _time;
    ace_fortify_timeCostCoefficient = 0;
};

true
