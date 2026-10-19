/*
 * The Med Scanner's squad list, used by the HUD. Leader first, then squad order.
 *
 * Dead members drop out of their group in Arma, so the list is remembered: a dead member stays
 * on as KIA until they respawn (same name, replaces the old row) or their body is deleted. A dead player
 * also drops off if they disconnect or respawn into another group.
 * The list resets when the player changes group.
 *
 * Arguments:
 * 0: Player's unit <OBJECT>
 *
 * Return Value:
 * [[name, unit, player UID], ...] <ARRAY>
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
    // A body can lose its player UID, so keep the one seen while they were alive
    private _uid = getPlayerUID _x;
    if (_uid == "" && {_index != -1}) then {_uid = (_members select _index) param [2, ""]};
    if (_index == -1) then {
        _members pushBack [_name, _x, _uid];
    } else {
        _members set [_index, [_name, _x, _uid]];
    };
} forEach _current;

// Keep current members, and dead ones whose body still exists. A dead player only stays while they're connected and
// haven't respawned into another group, so anyone who disconnected or moved squads drops off. Anyone who left alive
// is dropped
private _users = createHashMapFromArray (allUsers apply {
    private _info = getUserInfo _x;
    [_info select 2, _info select 10]
});
_members = _members select {
    _x params ["", "_member", ["_uid", ""]];
    // exitWith inside select ends the whole select and returns that value, so this is written as one expression
    private _now = if (_uid in _users) then {_users get _uid} else {objNull};
    (_member in _current) || {
        !isNull _member && {!alive _member} && {
            _uid == "" || {
                (_uid in _users) && {isNull _now || {_now == _member} || {!alive _now} || {group _now == _group}}
            }
        }
    }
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
