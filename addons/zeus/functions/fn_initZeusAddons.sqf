/*
 * Author: NiklasKy
 * Activates loaded 60th addons during mission initialization and registers
 * existing curator modules. Only the server changes curator permissions.
 */
if (!isServer) exitWith {};

private _addonConfigs = "true" configClasses (configFile >> "CfgPatches");
solar_60th_zeus_addons = (_addonConfigs select
{
    (toLower (configName _x)) find "solar_60th_" == 0
}) apply {configName _x};

// Addon activation is only supported before the mission starts.
if (time == 0) then
{
    solar_60th_zeus_addons call BIS_fnc_activateAddons;
};

{
    [_x] call solar_60th_fnc_registerCuratorAddons;
} forEach allCurators;
