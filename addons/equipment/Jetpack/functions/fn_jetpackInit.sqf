/*
 * postInit, runs per player since ACE does damage where the unit's local
 */
if (!hasInterface) exitWith {};

[{
    [call CBA_fnc_currentUnit] call solar_60th_fnc_jetpackFallDamage;
}, 0] call CBA_fnc_addPerFrameHandler;
