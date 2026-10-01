/*
 * Creates the Mine Detector HUD's controls on the display. Called once per display by
 * solar_60th_fnc_mineDetectorUpdate. Later controls draw on top, so each part is created back to front.
 *
 * Arguments:
 * 0: Mine Detector display <DISPLAY>
 *
 * Return Value:
 * Controls <HASHMAP>
 *   band, tab, tabText, dot, title:  header (MIN-DET tab, live dot, state)
 *   scope:             scope background
 *   rangeLines:        forward range marks at 25, 50, 75 and 100% of range
 *   rangeLabels:       their distances
 *   axisV, axisH:      lines through you
 *   cone:              the two cone edges (rotated pictures)
 *   sweep:             the sweep line
 *   blips:             contact blips, 24
 *   you:               your marker
 *   meter:             signal meter segments, 16
 *   readout:           nearest contact and counts
 *   brackets:          an accent L in each corner of the panel, 8 bars, on top of everything
 *   holoScan, holoAure: scan line sweeping down the panel, Aurebesh caption just outside it
 */
params ["_display"];

private _fnc_box = {_display ctrlCreate ["solar_60th_mineDetector_box", -1]};
private _fnc_line = {_display ctrlCreate ["solar_60th_mineDetector_line", -1]};
private _fnc_text = {_display ctrlCreate ["solar_60th_mineDetector_text", -1]};
private _fnc_many = {
    params ["_count", "_fnc"];
    private _ctrls = [];
    for "_i" from 1 to _count do {_ctrls pushBack (call _fnc)};
    _ctrls
};

private _controls = createHashMap;
_controls set ["band", call _fnc_box];
_controls set ["tab", call _fnc_box];
_controls set ["tabText", call _fnc_text];
_controls set ["dot", call _fnc_box];
_controls set ["title", call _fnc_text];
_controls set ["scope", call _fnc_box];
_controls set ["rangeLines", [4, _fnc_box] call _fnc_many];
_controls set ["rangeLabels", [4, _fnc_text] call _fnc_many];
_controls set ["axisV", call _fnc_box];
_controls set ["axisH", call _fnc_box];
_controls set ["cone", [2, _fnc_line] call _fnc_many];
_controls set ["sweep", call _fnc_box];
_controls set ["blips", [24, _fnc_box] call _fnc_many];
_controls set ["you", call _fnc_box];
_controls set ["meter", [16, _fnc_box] call _fnc_many];
_controls set ["readout", call _fnc_text];
_controls set ["brackets", [8, _fnc_box] call _fnc_many];
_controls set ["holoScan", call _fnc_box];
_controls set ["holoAure", call _fnc_text];

{
    if (_y isEqualType controlNull) then {_y ctrlShow false} else {{_x ctrlShow false} forEach _y};
} forEach _controls;

_display setVariable ["solar_60th_mineDetector_controls", _controls];
_controls
