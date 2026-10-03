/*
 * Turns the mine detector on or off. Called by the Toggle Mine Detector keybind (fn_mineDetectorInit).
 * Won't turn on without an engineer helmet (solar_60th_fnc_mineDetectorCanUse), and says why.
 *
 * Return Value:
 * Handled <BOOL>
 */
if (solar_60th_mineDetector_active) exitWith {
    solar_60th_mineDetector_active = false;
    true
};

private _unit = call CBA_fnc_currentUnit;
if (!alive _unit) exitWith {false};

([_unit] call solar_60th_fnc_mineDetectorCanUse) params ["_canUse", "_reason"];
if (!_canUse) exitWith {
    [["MINE DETECTOR", 1.2, (solar_60th_mineDetector_colorAccent select [0, 3]) + [1]], [_reason]] call CBA_fnc_notify;
    true
};

solar_60th_mineDetector_active = true;
solar_60th_mineDetector_nextScan = 0;
solar_60th_mineDetector_nextUpdate = 0;
true
