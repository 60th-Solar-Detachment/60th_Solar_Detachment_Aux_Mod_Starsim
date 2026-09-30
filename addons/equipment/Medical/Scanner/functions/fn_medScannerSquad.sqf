/*
 * The Med Scanner's squad list, shared by the HUD and the scanner interface. Leader first, then squad order.
 *
 * Dead members drop out of their group in Arma, so the list is remembered: a dead member stays
 * on as KIA until they respawn (same name, replaces the old row) or their body is deleted.
 * The list resets when the player changes group.
 *
 * Arguments:
 * 0: Player's unit <OBJECT>
 *
 * Return Value:
 * [[name, unit], ...] <ARRAY>
 */
params ["_unit"];

private _group = group _unit;
if (_group isNotEqualTo (missionNamespace getVariable ["solar_60th_medScanner_group", grpNull])) then {
    solar_60th_medScanner_group = _group;
    solar_60th_medScanner_members = [];
};

private _current = units _group;
private _members = solar_60th_medScanner_members;
{
    private _name = name _x;
    private _index = _members findIf {(_x select 0) == _name};
    if (_index == -1) then {
        _members pushBack [_name, _x];
    } else {
        _members set [_index, [_name, _x]];
    };
} forEach _current;

// Keep current members, and dead ones whose body still exists. Anyone who left alive is dropped
_members = _members select {
    private _member = _x select 1;
    (_member in _current) || {!isNull _member && {!alive _member}}
};

// Squad leader at the top
private _leader = leader _group;
private _leaderIndex = _members findIf {(_x select 1) == _leader};
if (_leaderIndex > 0) then {
    private _leaderEntry = _members deleteAt _leaderIndex;
    _members = [_leaderEntry] + _members;
};

solar_60th_medScanner_members = _members;
_members
