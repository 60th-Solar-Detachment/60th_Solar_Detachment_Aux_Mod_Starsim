/*
 * Registers the 60th preset on the server when Auto-Enable is on, then reads the solar_60th_Fortify config and hooks
 * the logistics check and build times into ACE Fortify.
 */
if (isServer && {solar_60th_fortify_autoEnable}) then {
    // Wait for the mission start so a Fortify module or init script gets in first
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
// ACE lower-cases categories when objects are registered (ace_fortify_fnc_registerObjects), and `in` is case-sensitive
solar_60th_fortify_logisticsCategories = getArray (_cfg >> "logisticsCategories") apply {toLower _x};

// classname (lower case) -> [build time, menu label]
solar_60th_fortify_objects = createHashMap;
{
    _x params ["_classname", "_time", "_label"];
    solar_60th_fortify_objects set [toLower _classname, [_time, _label]];
} forEach getArray (_cfg >> "objects");

// category (lower case) -> category as written in objects.hpp, for fn_fortifyAddActions to put ACE's lower-casing back
solar_60th_fortify_categories = createHashMap;
{
    private _category = _x param [2, ""];
    if (_category != "") then {solar_60th_fortify_categories set [toLower _category, _category]};
} forEach getArray (configFile >> "ACEX_Fortify_Presets" >> "solar_60th_republic" >> "objects");

[{_this call solar_60th_fnc_fortifyCanDeploy}] call ace_fortify_fnc_addDeployHandler;
