/*
 * Creates the Med Scanner HUD's header, row and footer controls on the display. Called once per display by
 * solar_60th_fnc_medScannerUpdate. Later controls draw on top, so each group is created back to front.
 *
 * Arguments:
 * 0: Med Scanner display <DISPLAY>
 *
 * Return Value:
 * [header, rows, footer] <ARRAY>
 *   header: [band, live dot, title, [squad health bar segments: OK, injured, critical, KIA]]
 *   rows:   [[background, status strip, blood bar background, blood bar fill, main text, detail text], ...]
 *   footer: [divider, text]
 */
params ["_display"];

private _fnc_box = {_display ctrlCreate ["solar_60th_medScanner_box", -1]};
private _fnc_text = {_display ctrlCreate ["solar_60th_medScanner_text", -1]};

private _header = [call _fnc_box, call _fnc_box, call _fnc_text, [call _fnc_box, call _fnc_box, call _fnc_box, call _fnc_box]];

private _rows = [];
for "_i" from 1 to 12 do {
    _rows pushBack [call _fnc_box, call _fnc_box, call _fnc_box, call _fnc_box, call _fnc_text, call _fnc_text];
};

private _footer = [call _fnc_box, call _fnc_text];

private _controls = [_header, _rows, _footer];
{
    {
        if (_x isEqualType controlNull) then {
            _x ctrlShow false;
        } else {
            {
                if (_x isEqualType controlNull) then {_x ctrlShow false} else {{_x ctrlShow false} forEach _x};
            } forEach _x;
        };
    } forEach _x;
} forEach _controls;

_display setVariable ["solar_60th_medScanner_controls", _controls];
_controls
