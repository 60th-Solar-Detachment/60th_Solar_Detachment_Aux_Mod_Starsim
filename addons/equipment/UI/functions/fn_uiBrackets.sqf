/*
 * Places 8 bars as an accent L in each corner of an area, clone helmet style. The arm is the same number of pixels
 * across and down; bars are 2 pixels thick.
 *
 * Arguments:
 * 0: The 8 bars <ARRAY of CONTROLs>
 * 1: Area [x, y, w, h] <ARRAY>
 * 2: Colour [r, g, b, a] <ARRAY>
 * 3: Arm length, in x units <NUMBER> (default: 0.012)
 * 4: Keep each arm within a third of the area, for small areas <BOOL> (default: false)
 *
 * Return Value:
 * None
 */
params ["_bars", "_area", "_color", ["_arm", 0.012], ["_clamp", false]];
_area params ["_left", "_top", "_width", "_height"];

private _armW = _arm;
private _armH = _arm * pixelH / pixelW;
if (_clamp) then {
    _armW = _armW min (_width / 3);
    _armH = _armH min (_height / 3);
};
private _thickW = 2 * pixelW;
private _thickH = 2 * pixelH;
private _right = _left + _width;
private _bottom = _top + _height;

{
    private _bar = _bars select _forEachIndex;
    _bar ctrlSetBackgroundColor _color;
    _bar ctrlSetPosition _x;
    _bar ctrlCommit 0;
    _bar ctrlShow true;
} forEach [
    [_left, _top, _armW, _thickH], [_left, _top, _thickW, _armH],
    [_right - _armW, _top, _armW, _thickH], [_right - _thickW, _top, _thickW, _armH],
    [_left, _bottom - _thickH, _armW, _thickH], [_left, _bottom - _armH, _thickW, _armH],
    [_right - _armW, _bottom - _thickH, _armW, _thickH], [_right - _thickW, _bottom - _armH, _thickW, _armH]
];
