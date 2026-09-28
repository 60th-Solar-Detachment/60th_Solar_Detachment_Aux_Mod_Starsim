/* Applies the active snapshot policy to one local ACE Arsenal box. */

params [["_target", objNull, [objNull]]];

if (!hasInterface || {isNull _target}) exitWith {false};

private _snapshot = missionNamespace getVariable ["solar_60th_arsenal_activeSnapshot", call solar_60th_fnc_getEmbeddedSnapshot];
if !([_snapshot] call solar_60th_fnc_validateSnapshot) then
{
    _snapshot = call solar_60th_fnc_getEmbeddedSnapshot;
    missionNamespace setVariable ["solar_60th_arsenal_activeSnapshot", _snapshot];
    missionNamespace setVariable ["solar_60th_arsenal_snapshotSource", "embedded"];
};

private _allowedItems = (_snapshot get "arsenal") get "allowedItems";
private _source = missionNamespace getVariable ["solar_60th_arsenal_snapshotSource", "embedded"];

if (_target getVariable ["solar_60th_aceArsenalInitialized", false]) then
{
    [_target, false] call ace_arsenal_fnc_removeBox;
};

if (_source isEqualTo "embedded") then
{
    [_target, true, false] call ace_arsenal_fnc_initBox;
}
else
{
    [_target, _allowedItems, false] call ace_arsenal_fnc_initBox;
};
_target setVariable ["solar_60th_aceArsenalInitialized", true];

if (_source isEqualTo "embedded") then
{
    diag_log format ["[60th Arsenal] Initialized unrestricted ACE Arsenal on %1 from embedded fallback.", _target];
}
else
{
    diag_log format
    [
        "[60th Arsenal] Applied %1 allowed items to %2 from '%3'.",
        count _allowedItems,
        _target,
        _source
    ];
};
true
