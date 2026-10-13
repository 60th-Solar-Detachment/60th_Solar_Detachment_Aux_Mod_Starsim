/*
 * Runs on every unit and vehicle (CBA InitPost). Anything from the [60th] Static OPFOR faction has PATH disabled so it
 * holds its spot but can still turn and shoot. For a vehicle that means its crew, who get in after it spawns (Eden,
 * Zeus) and can change later.
 */
params ["_entity"];

if (getNumber (configOf _entity >> "solar_60th_disablePath") != 1) exitWith {};

if (_entity isKindOf "CAManBase") exitWith {
    if (local _entity) then {
        _entity disableAI "PATH";
    };
};

_entity addEventHandler ["GetIn", {
    params ["", "", "_unit"];
    if (local _unit) then {
        _unit disableAI "PATH";
    };
}];

[{
    {
        if (local _x) then {
            _x disableAI "PATH";
        };
    } forEach crew _this;
}, _entity, 1] call CBA_fnc_waitAndExecute;
