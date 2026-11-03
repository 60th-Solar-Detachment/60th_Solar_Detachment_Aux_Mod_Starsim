/*
 * Finds every mine and explosive within range of a unit, in any direction. The cone is applied every frame by
 * solar_60th_fnc_mineDetectorUpdate, so this only runs twice a second.
 *
 * Picks up placed mines (allMines, which includes ACE explosives) and anything ACE's mine detector counts
 * as detectable (ace_minedetector_detectable = 1, e.g. IEDs and pipe bombs), when ACE is loaded.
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
    // Only ACE's detectable classes (and their children, filtered back out above), not every object in range
    } forEach (nearestObjects [_unit, keys _detectable, _range]);
};

_found
