/*
 * Starts the jetpack fall damage check. Runs on postInit.
 * Runs on each player's own machine, since ACE handles damage where the unit is local.
 */
if (!hasInterface) exitWith {};

[{
    [call CBA_fnc_currentUnit] call solar_60th_fnc_jetpackFallDamage;
}, 0] call CBA_fnc_addPerFrameHandler;
