/*
 * Despawn Mine button. Asks the server to remove your last empty vehicle
 */
private _terminal = missionNamespace getVariable ["solar_60th_spawner_terminal", objNull];
if (isNull _terminal) exitWith {};

["Requesting despawn...", true] call solar_60th_fnc_spawnerStatus;
["solar_60th_spawner_despawn", [_terminal, player]] call CBA_fnc_serverEvent;
