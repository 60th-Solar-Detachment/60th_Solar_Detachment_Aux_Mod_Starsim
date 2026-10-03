/*
 * Starts the night visor loop. Runs on postInit.
 * Four times a second: in night vision or thermals, a helmet with solar_60th_visorNight is swapped for its night
 * version; in normal vision, a night version (solar_60th_visorDay) is swapped back for the day helmet.
 */
if (!hasInterface) exitWith {};

[{
    private _unit = call CBA_fnc_currentUnit;
    if (!alive _unit || {!local _unit}) exitWith {};
    private _headgear = headgear _unit;
    if (_headgear == "") exitWith {};

    // 0 normal, 1 night vision, 2 thermals
    private _night = currentVisionMode _unit > 0;
    private _swap = getText (configFile >> "CfgWeapons" >> _headgear >> (["solar_60th_visorDay", "solar_60th_visorNight"] select _night));
    if (_swap != "") then {
        _unit addHeadgear _swap;
    };
}, 0.25] call CBA_fnc_addPerFrameHandler;
