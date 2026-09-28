/* Installs a safe local fallback before a server snapshot can arrive. */

if (!hasInterface) exitWith {};

if (isNil {missionNamespace getVariable "solar_60th_arsenal_activeSnapshot"}) then
{
    missionNamespace setVariable ["solar_60th_arsenal_activeSnapshot", call solar_60th_fnc_getEmbeddedSnapshot];
    missionNamespace setVariable ["solar_60th_arsenal_snapshotSource", "embedded"];
};

if (isNil {missionNamespace getVariable "solar_60th_arsenal_registeredBoxes"}) then
{
    missionNamespace setVariable ["solar_60th_arsenal_registeredBoxes", []];
};

diag_log format
[
    "[60th Arsenal] Client initialized with snapshot source '%1'.",
    missionNamespace getVariable ["solar_60th_arsenal_snapshotSource", "embedded"]
];
