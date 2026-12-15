/* Sets up a box with our whitelist only */

params [["_target", objNull, [objNull]]];

if (!hasInterface || {isNull _target}) exitWith {false};

private _allowedItems = call solar_60th_fnc_getArsenalItems;

// clear whatever ACE already had
[_target, false] call ace_arsenal_fnc_removeBox;

// bad/empty list = empty arsenal, never full
[_target, _allowedItems, false] call ace_arsenal_fnc_initBox;

diag_log format
[
    "[60th Arsenal] Applied %1 allowed items to %2 from the aux mod.",
    count _allowedItems,
    _target
];
true
