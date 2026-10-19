/*
 * A panel's frame, clone helmet style: background, holo scan line, a faint accent rule along the top and an accent L
 * in each corner.
 *
 * Arguments:
 * 0: Background box <CONTROL>
 * 1: Scan line box <CONTROL>
 * 2: Rule box <CONTROL>
 * 3: The 8 bracket bars <ARRAY of CONTROLs>
 * 4: Area [x, y, w, h] <ARRAY>
 * 5: Background colour [r, g, b, a] <ARRAY>
 * 6: Accent colour [r, g, b(, a)] <ARRAY>
 * 7: Bracket arm length, in x units <NUMBER> (default: 0.012)
 *
 * Return Value:
 * None
 */
params ["_bg", "_scan", "_rule", "_bars", "_area", "_background", "_accent", ["_arm", 0.012]];
_area params ["_left", "_top", "_width"];

[_bg, _background, _area] call solar_60th_fnc_uiSetBox;
[_scan, _area, [_accent, 0.22] call solar_60th_fnc_uiRGBA] call solar_60th_fnc_uiScan;
[_rule, [_accent, 0.45] call solar_60th_fnc_uiRGBA, [_left, _top, _width, pixelH]] call solar_60th_fnc_uiSetBox;
[_bars, _area, [_accent, 1] call solar_60th_fnc_uiRGBA, _arm] call solar_60th_fnc_uiBrackets;
