/*
 * Spawn button / double click. Asks the server to spawn the selected vehicle
 */
private _terminal = missionNamespace getVariable ["solar_60th_spawner_terminal", objNull];
private _class = missionNamespace getVariable ["solar_60th_spawner_selected", ""];
if (isNull _terminal) exitWith {};
if (_class == "") exitWith {["Pick a vehicle first.", false] call solar_60th_fnc_spawnerStatus};

["Requesting vehicle...", true] call solar_60th_fnc_spawnerStatus;
["solar_60th_spawner_request", [_terminal, _class, player]] call CBA_fnc_serverEvent;
