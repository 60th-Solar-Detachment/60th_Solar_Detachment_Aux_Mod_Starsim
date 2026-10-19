/*
 * Puts an accent L in each corner of an area, clone helmet style. Used by the full screen interfaces
 * (Squad Cameras, Med Scanner) to frame the window, lists, tiles and feeds. The HUD panels draw their own.
 *
 * Arguments:
 * 0: Display <DISPLAY>
 * 1: Area [x, y, w, h] <ARRAY>, usually a control's ctrlPosition
 * 2: Colour [r, g, b, a] <ARRAY>
 * 3: Arm length, in x units <NUMBER> (default: 0.012)
 * 4: Outset, how far outside the area the corners sit, in x units <NUMBER> (default: 0)
 *
 * Return Value:
 * The 8 bars <ARRAY of CONTROLs>
 */
params ["_display", "_area", "_color", ["_arm", 0.012], ["_outset", 0]];
_area params ["_x0", "_y0", "_w", "_h"];

private _outsetH = _outset * pixelH / pixelW;
private _bars = [];
for "_i" from 1 to 8 do {
    private _bar = _display ctrlCreate ["solar_60th_hud_box", -1];
    _bar ctrlEnable false; // never takes clicks meant for the list or button under it
    _bars pushBack _bar;
};
[_bars, [_x0 - _outset, _y0 - _outsetH, _w + 2 * _outset, _h + 2 * _outsetH], _color, _arm, true] call solar_60th_fnc_uiBrackets;
_bars
