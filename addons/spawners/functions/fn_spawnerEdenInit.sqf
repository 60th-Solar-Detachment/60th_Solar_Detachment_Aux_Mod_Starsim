/*
 * Eden: start drawing the pad rings. Called from Cfg3DEN on open/new/back from preview
 */
if (!is3DEN) exitWith {};

if (!isNil "solar_60th_spawner_edenHandler") then {
    removeMissionEventHandler ["Draw3D", solar_60th_spawner_edenHandler];
};
solar_60th_spawner_edenPads = [];
solar_60th_spawner_edenNext = 0;
solar_60th_spawner_edenHandler = addMissionEventHandler ["Draw3D", {call solar_60th_fnc_spawnerEdenDraw}];
