/* Performs defensive client-side validation of a decoded snapshot HashMap. */

params [["_snapshot", createHashMap, [createHashMap]]];

private _isBoundedString =
{
    params ["_value", "_maximumLength"];
    _value isEqualType "" && {count _value > 0} && {count _value <= _maximumLength}
};

if ((_snapshot getOrDefault ["schemaVersion", -1]) isNotEqualTo 1) exitWith {false};

private _profile = _snapshot getOrDefault ["profile", createHashMap];
private _revision = _snapshot getOrDefault ["revision", createHashMap];
private _arsenal = _snapshot getOrDefault ["arsenal", createHashMap];
if !(_profile isEqualType createHashMap) exitWith {false};
if !(_revision isEqualType createHashMap) exitWith {false};
if !(_arsenal isEqualType createHashMap) exitWith {false};

private _profileKey = _profile getOrDefault ["key", ""];
private _profileName = _profile getOrDefault ["displayName", ""];
private _revisionNumber = _revision getOrDefault ["number", 0];
private _revisionHash = _revision getOrDefault ["sha256", ""];
if !([_profileKey, 64] call _isBoundedString) exitWith {false};
if !([_profileName, 128] call _isBoundedString) exitWith {false};
if !(_revisionNumber isEqualType 0 && {_revisionNumber >= 1}) exitWith {false};
if !(_revisionHash isEqualType "" && {count _revisionHash isEqualTo 64}) exitWith {false};

private _allowedItems = _arsenal getOrDefault ["allowedItems", []];
private _kits = _arsenal getOrDefault ["kits", []];
if !(_allowedItems isEqualType [] && {count _allowedItems >= 1} && {count _allowedItems <= 4096}) exitWith {false};
if !(_kits isEqualType [] && {count _kits >= 1} && {count _kits <= 128}) exitWith {false};

private _valid = true;
private _uniqueItems = [];
{
    if !(_x isEqualType "" && {count _x >= 1} && {count _x <= 192}) exitWith {_valid = false};
    if (_x in _uniqueItems) exitWith {_valid = false};
    _uniqueItems pushBack _x;
} forEach _allowedItems;
if (!_valid) exitWith {false};

private _uniqueKitIds = [];
{
    if !(_x isEqualType createHashMap) exitWith {_valid = false};
    private _kitId = _x getOrDefault ["id", ""];
    private _displayName = _x getOrDefault ["displayName", ""];
    private _loadout = _x getOrDefault ["loadout", []];

    if !([_kitId, 64] call _isBoundedString) exitWith {_valid = false};
    if !([_displayName, 128] call _isBoundedString) exitWith {_valid = false};
    if !(_loadout isEqualType [] && {_loadout isNotEqualTo []}) exitWith {_valid = false};
    if (_kitId in _uniqueKitIds) exitWith {_valid = false};
    _uniqueKitIds pushBack _kitId;
} forEach _kits;

_valid && {"arc_default" in _uniqueKitIds} && {"abn_default" in _uniqueKitIds}
