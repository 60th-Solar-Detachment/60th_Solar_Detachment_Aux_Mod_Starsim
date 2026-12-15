/*
 * Registers the preset (server, if Auto-Enable) and hooks our logistics check + build times into ACE Fortify
 */
if (isServer && {solar_60th_fortify_autoEnable}) then {
    // wait for mission start so a module/init script can go first
    [{time > 0}, {
        private _side = [west, east, independent] select solar_60th_fortify_autoSide;
        if (isNil {missionNamespace getVariable format ["ace_fortify_Objects_%1", _side]}) then {
            [_side, -1, ["solar_60th_republic"] call ace_fortify_fnc_getPlaceableSet] call ace_fortify_fnc_registerObjects;
        };
    }] call CBA_fnc_waitUntilAndExecute;
};

if (!hasInterface) exitWith {};

private _cfg = configFile >> "solar_60th_Fortify";
solar_60th_fortify_logisticsVehicles = getArray (_cfg >> "logisticsVehicles");
solar_60th_fortify_logisticsRadius = getNumber (_cfg >> "logisticsRadius");
// ACE lowercases categories and `in` is case sensitive
solar_60th_fortify_logisticsCategories = getArray (_cfg >> "logisticsCategories") apply {toLower _x};

// classname (lower case) -> [build time, menu label]
solar_60th_fortify_objects = createHashMap;
{
    _x params ["_classname", "_time", "_label"];
    solar_60th_fortify_objects set [toLower _classname, [_time, _label]];
} forEach getArray (_cfg >> "objects");

// lowercase -> original case, for fortifyAddActions
solar_60th_fortify_categories = createHashMap;
{
    private _category = _x param [2, ""];
    if (_category != "") then {solar_60th_fortify_categories set [toLower _category, _category]};
} forEach getArray (configFile >> "ACEX_Fortify_Presets" >> "solar_60th_republic" >> "objects");

[{_this call solar_60th_fnc_fortifyCanDeploy}] call ace_fortify_fnc_addDeployHandler;
