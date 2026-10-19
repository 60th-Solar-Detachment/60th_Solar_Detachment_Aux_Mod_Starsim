/*
 * A colour with a new alpha.
 *
 * Arguments:
 * 0: Colour [r, g, b] or [r, g, b, a] <ARRAY>
 * 1: Alpha <NUMBER>
 *
 * Return Value:
 * [r, g, b, a] <ARRAY>
 */
params ["_color", "_alpha"];

(_color select [0, 3]) + [_alpha]
