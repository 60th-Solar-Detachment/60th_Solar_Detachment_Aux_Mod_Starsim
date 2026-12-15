/*
 * Colours, positions and shows a box (text control used as a rectangle).
 *
 * Arguments:
 * 0: Control <CONTROL>
 * 1: Colour [r, g, b, a] <ARRAY>
 * 2: Position [x, y, w, h] <ARRAY>
 *
 * Return Value:
 * None
 */
params ["_ctrl", "_color", "_position"];

_ctrl ctrlSetBackgroundColor _color;
_ctrl ctrlSetPosition _position;
_ctrl ctrlCommit 0;
_ctrl ctrlShow true;
