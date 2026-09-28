/* Applies one kit from the active mission snapshot to a local unit. */

params
[
    ["_kitId", "", [""]],
    ["_unit", objNull, [objNull]]
];

if (isNull _unit || {!local _unit}) exitWith {false};

private _snapshot = missionNamespace getVariable ["solar_60th_arsenal_activeSnapshot", call solar_60th_fnc_getEmbeddedSnapshot];
private _kits = (_snapshot get "arsenal") get "kits";
private _kitIndex = _kits findIf {(_x getOrDefault ["id", ""]) isEqualTo _kitId};

if (_kitIndex < 0) exitWith
{
    hint "The selected kit is unavailable. Contact a mission administrator.";
    diag_log format ["[60th Arsenal] Unknown kit '%1' was requested.", _kitId];
    false
};

private _kit = _kits select _kitIndex;
private _kitName = _kit get "displayName";
private _loadout = +(_kit get "loadout");

if !(_loadout isEqualType [] && {_loadout isNotEqualTo []}) exitWith
{
    hint format ["%1 is invalid. Contact a mission administrator.", _kitName];
    diag_log format ["[60th Arsenal] Rejected invalid loadout for '%1'.", _kitId];
    false
};

private _isExtendedLoadout =
    count _loadout isEqualTo 2
    && {_loadout select 0 isEqualType []}
    && {_loadout select 1 isEqualType [] || {_loadout select 1 isEqualType createHashMap}};

if (_isExtendedLoadout) then
{
    if (_loadout select 1 isEqualType []) then
    {
        _loadout set [1, createHashMapFromArray (_loadout select 1)];
    };

    [_unit, _loadout] call CBA_fnc_setLoadout;
}
else
{
    _unit setUnitLoadout _loadout;
};

hint format ["%1 applied.", _kitName];
diag_log format
[
    "[60th Arsenal] %1 applied to %2 (%3) from '%4'.",
    _kitName,
    name _unit,
    getPlayerUID _unit,
    missionNamespace getVariable ["solar_60th_arsenal_snapshotSource", "embedded"]
];
true
