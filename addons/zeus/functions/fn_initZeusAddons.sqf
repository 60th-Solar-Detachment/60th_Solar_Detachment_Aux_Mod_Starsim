/*
 * Author: NiklasKy
 * Activates our addons at mission init and registers existing curators. Server only for perms.
 */
if (!isServer) exitWith {};

private _addonConfigs = "true" configClasses (configFile >> "CfgPatches");
solar_60th_zeus_addons = (_addonConfigs select
{
    (toLower (configName _x)) find "solar_60th_" == 0
}) apply {configName _x};

// only works before mission start
if (time == 0) then
{
    solar_60th_zeus_addons call BIS_fnc_activateAddons;
};

{
    [_x] call solar_60th_fnc_registerCuratorAddons;
} forEach allCurators;
