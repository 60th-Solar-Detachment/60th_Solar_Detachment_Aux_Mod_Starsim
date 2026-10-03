/*
 * Sets the airborne condition for everyone: how freely jetpacks may be used. Called by the Airborne Status buttons on
 * the Squad Lead Panel. Stored as solar_60th_airborne_condition = [condition, set by, time], shared with every machine
 * (and players who join later), and shown on the Notifications panel of every Airborne helmet's HUD.
 *
 * Arguments:
 * 0: Condition, 0 = Green (free use), 1 = Yellow (limited), 2 = Red (emergency only), 3 = Black (no use) <NUMBER>
 *
 * Return Value:
 * Set <BOOL>
 */
params [["_condition", 0, [0]]];

private _unit = call CBA_fnc_currentUnit;
if !([_unit] call solar_60th_fnc_slPanelCanUse) exitWith {false};

private _time = date;
missionNamespace setVariable [
    "solar_60th_airborne_condition",
    [
        (round _condition max 0) min 3,
        name _unit,
        format ["%1:%2", [_time select 3, 2] call CBA_fnc_formatNumber, [_time select 4, 2] call CBA_fnc_formatNumber]
    ],
    true
];

solar_60th_hud_nextUpdate = 0; // own HUD shows it straight away
call solar_60th_fnc_slPanelUpdate;
true
