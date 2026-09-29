/* Receives the server-authoritative mission snapshot and updates local 60th boxes. */

params
[
    ["_snapshotJson", "", [""]],
    ["_source", "unknown", [""]]
];

if (!hasInterface) exitWith {false};

if (isRemoteExecuted && {remoteExecutedOwner isNotEqualTo 2}) exitWith
{
    diag_log format ["[60th Arsenal] Rejected snapshot from remote owner %1.", remoteExecutedOwner];
    false
};

if (_snapshotJson isEqualTo "" || {count _snapshotJson > 64 * 1024}) exitWith
{
    diag_log "[60th Arsenal] Rejected empty or oversized snapshot payload.";
    false
};

private _snapshot = fromJSON _snapshotJson;
if !([_snapshot] call solar_60th_fnc_validateSnapshot) exitWith
{
    diag_log "[60th Arsenal] Rejected invalid snapshot payload.";
    false
};

missionNamespace setVariable ["solar_60th_arsenal_activeSnapshot", _snapshot];
missionNamespace setVariable ["solar_60th_arsenal_snapshotSource", _source];

private _registeredBoxes = missionNamespace getVariable ["solar_60th_arsenal_registeredBoxes", []];
{
    if (!isNull _x) then
    {
        [_x] call solar_60th_fnc_configureArsenalBox;
    };
} forEach _registeredBoxes;

private _revision = (_snapshot get "revision") get "number";
diag_log format ["[60th Arsenal] Activated revision %1 from '%2'.", _revision, _source];
true
