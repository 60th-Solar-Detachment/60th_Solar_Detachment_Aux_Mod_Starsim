/*
 * Every mine/explosive in range, any direction (cone is done in mineDetectorUpdate). Runs twice a second.
 * allMines (includes ACE explosives) + ACE's ace_minedetector_detectable stuff like IEDs.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Mines and explosives in range <ARRAY>
 */
params ["_unit"];

private _range = solar_60th_mineDetector_range;
private _found = allMines select {(_x distance _unit) <= _range};

private _detectable = uiNamespace getVariable ["ace_minedetector_detectableClasses", createHashMap];
if (count _detectable > 0) then {
    {
        if ((typeOf _x) in _detectable && {!(_x in _found)} && {((getModelInfo _x) select 0) != "empty.p3d"}) then {
            _found pushBack _x;
        };
    // only ACE's detectable classes, not everything nearby
    } forEach (nearestObjects [_unit, keys _detectable, _range]);
};

_found
