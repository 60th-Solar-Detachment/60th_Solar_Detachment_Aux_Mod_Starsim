/*
 * Author: NiklasKy
 * Adds only 60th addons to a curator's existing addon list. Used for both
 * existing and newly created Game Master modules without changing their addon mode.
 */
params [
    ["_curator", objNull, [objNull]]
];

if (!isServer || {isNull _curator}) exitWith {};
if (_curator getVariable ["solar_60th_zeus_registrationQueued", false]) exitWith {};

_curator setVariable ["solar_60th_zeus_registrationQueued", true];

// Apply after the module's own initialization has set its addon filter.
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
