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

private _aspect = pixelH / pixelW;
private _outsetH = _outset * _aspect;
_x0 = _x0 - _outset;
_y0 = _y0 - _outsetH;
_w = _w + 2 * _outset;
_h = _h + 2 * _outsetH;

private _armW = _arm min (_w / 3);
private _armH = (_arm * _aspect) min (_h / 3);
private _thickW = 2 * pixelW;
private _thickH = 2 * pixelH;
private _right = _x0 + _w;
private _bottom = _y0 + _h;

[
    [_x0, _y0, _armW, _thickH], [_x0, _y0, _thickW, _armH],
    [_right - _armW, _y0, _armW, _thickH], [_right - _thickW, _y0, _thickW, _armH],
    [_x0, _bottom - _thickH, _armW, _thickH], [_x0, _bottom - _armH, _thickW, _armH],
    [_right - _armW, _bottom - _thickH, _armW, _thickH], [_right - _thickW, _bottom - _armH, _thickW, _armH]
] apply {
    private _bar = _display ctrlCreate ["solar_60th_hud_box", -1];
    _bar ctrlSetBackgroundColor _color;
    _bar ctrlSetPosition _x;
    _bar ctrlCommit 0;
    _bar ctrlEnable false; // never takes clicks meant for the list or button under it
    _bar
}
