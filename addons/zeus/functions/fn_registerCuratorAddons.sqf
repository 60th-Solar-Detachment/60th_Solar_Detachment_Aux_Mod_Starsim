/*
 * Author: NiklasKy
 * Adds our addons to a curator's list without changing its addon mode. Used for new and existing modules.
 */
params [
    ["_curator", objNull, [objNull]]
];

if (!isServer || {isNull _curator}) exitWith {};
if (_curator getVariable ["solar_60th_zeus_registrationQueued", false]) exitWith {};

_curator setVariable ["solar_60th_zeus_registrationQueued", true];

// after the module's own init sets its filter
[
    {
        params ["_curator"];

        if (isNull _curator) exitWith {};

        private _addons = missionNamespace getVariable ["solar_60th_zeus_addons", []];
        _curator addCuratorAddons _addons;

        diag_log format ["[60th Zeus] Enabled %1 60th addons for %2.", count _addons, _curator];
    },
    [_curator],
    1
] call CBA_fnc_waitAndExecute;
