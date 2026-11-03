/* Applies only the item whitelist packaged in the aux mod to one local box. */

params [["_target", objNull, [objNull]]];

if (!hasInterface || {isNull _target}) exitWith {false};

private _allowedItems = call solar_60th_fnc_getArsenalItems;

// Clear any existing local ACE content before installing the exact mod list.
[_target, false] call ace_arsenal_fnc_removeBox;

// An empty or invalid list stays restricted; never fall back to a full arsenal.
[_target, _allowedItems, false] call ace_arsenal_fnc_initBox;

diag_log format
[
    "[60th Arsenal] Applied %1 allowed items to %2 from the aux mod.",
    count _allowedItems,
    _target
];
true
