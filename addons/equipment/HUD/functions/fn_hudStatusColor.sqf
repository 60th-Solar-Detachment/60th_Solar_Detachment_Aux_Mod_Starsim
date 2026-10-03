/*
 * Colour of a status light: green, yellow, red or black. Used by the HUD Notifications panel and the Squad Lead Panel.
 *
 * Arguments:
 * 0: Status, 0 = green, 1 = yellow, 2 = red, 3 = black <NUMBER>
 *
 * Return Value:
 * [r, g, b] <ARRAY>
 */
params [["_status", 0]];

[
    [0.35, 0.8, 0.35],
    [0.95, 0.85, 0.3],
    [0.9, 0.2, 0.2],
    [0.04, 0.04, 0.04]
] select ((round _status max 0) min 3)
