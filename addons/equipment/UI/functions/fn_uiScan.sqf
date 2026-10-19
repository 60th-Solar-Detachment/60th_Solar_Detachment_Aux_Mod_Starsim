/*
 * Holo scan line: a faint line that sweeps down an area and fades out. Restarted only once the last sweep has
 * finished, so it animates smoothly however often the panel refreshes.
 *
 * Arguments:
 * 0: Control <CONTROL>
 * 1: Area [x, y, w, h] <ARRAY>
 * 2: Colour [r, g, b, a] <ARRAY>
 * 3: Seconds per sweep <NUMBER> (default: 3)
 *
 * Return Value:
 * None
 */
params ["_ctrl", "_area", "_color", ["_duration", 3]];
_area params ["_left", "_top", "_width", "_height"];

if (ctrlCommitted _ctrl) then {
    _ctrl ctrlSetBackgroundColor _color;
    _ctrl ctrlSetPosition [_left, _top, _width, 2 * pixelH];
    _ctrl ctrlSetFade 0;
    _ctrl ctrlCommit 0;
    _ctrl ctrlSetPosition [_left, _top + _height - 2 * pixelH, _width, 2 * pixelH];
    _ctrl ctrlSetFade 1;
    _ctrl ctrlCommit _duration;
};
_ctrl ctrlShow true;
