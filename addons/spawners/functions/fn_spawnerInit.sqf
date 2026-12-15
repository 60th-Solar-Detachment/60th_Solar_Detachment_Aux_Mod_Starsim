/*
 * postInit. Client asks, server spawns/despawns and sends back the result
 */
if (isServer) then {
    solar_60th_spawner_owned = createHashMap; // player ID -> vehicles they spawned, oldest first

    ["solar_60th_spawner_request", {_this call solar_60th_fnc_spawnerServerSpawn}] call CBA_fnc_addEventHandler;
    ["solar_60th_spawner_despawn", {_this call solar_60th_fnc_spawnerServerDespawn}] call CBA_fnc_addEventHandler;
};

if (hasInterface) then {
    ["solar_60th_spawner_result", {
        params ["_text", "_ok"];
        [_text, _ok] call solar_60th_fnc_spawnerStatus;
    }] call CBA_fnc_addEventHandler;
};
