/*
 * Creates the mine detector controls, once per display. Created back to front since later ones draw on top.
 *
 * Arguments:
 * 0: Mine Detector display <DISPLAY>
 *
 * Return Value:
 * Controls <HASHMAP>
 *   band, tab, tabText, dot, title:  header
 *   scope:             scope background
 *   rangeLines:        range marks, 25/50/75/100%
 *   rangeLabels:       their distances
 *   axisV, axisH:      crosshair lines
 *   cone:              cone edges
 *   sweep:             sweep line
 *   blips:             24 blips
 *   you:               player marker
 *   meter:             16 meter segments
 *   readout:           nearest contact + counts
 *   brackets:          corner brackets (8 bars)
 *   holoScan, holoAure: scan line + aurebesh caption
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

_controls call solar_60th_fnc_uiHide;

_display setVariable ["solar_60th_mineDetector_controls", _controls];
_controls
