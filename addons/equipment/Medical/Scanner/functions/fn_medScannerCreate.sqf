/*
 * Creates the scanner's header/rows/footer, once per display. Back to front.
 *
 * Arguments:
 * 0: Med Scanner display <DISPLAY>
 *
 * Return Value:
 * [header, rows, footer, brackets, holo] <ARRAY>
 *   header:   [band, live dot, title, [health bar segments: OK, injured, critical, KIA], tab, tab text]
 *   rows:     [[background, status strip, blood bar background, blood bar fill, main text, detail text], ...]
 *   footer:   [divider, text]
 *   brackets: 8 corner bars
 *   holo:     [scan line, aurebesh caption]
 */
params ["_display"];

private _fnc_box = {_display ctrlCreate ["solar_60th_medScanner_box", -1]};
private _fnc_text = {_display ctrlCreate ["solar_60th_medScanner_text", -1]};

private _band = call _fnc_box;
private _tab = call _fnc_box;
private _tabText = call _fnc_text;
private _header = [_band, call _fnc_box, call _fnc_text, [call _fnc_box, call _fnc_box, call _fnc_box, call _fnc_box], _tab, _tabText];

private _rows = [];
for "_i" from 1 to 12 do {
    _rows pushBack [call _fnc_box, call _fnc_box, call _fnc_box, call _fnc_box, call _fnc_text, call _fnc_text];
};

private _footer = [call _fnc_box, call _fnc_text];

private _brackets = [];
for "_i" from 1 to 8 do {_brackets pushBack (call _fnc_box)};

private _holo = [call _fnc_box, call _fnc_text];

private _controls = [_header, _rows, _footer, _brackets, _holo];
_controls call solar_60th_fnc_uiHide;

_display setVariable ["solar_60th_medScanner_controls", _controls];
_controls
