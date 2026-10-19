/*
 * A colour as a hex string for structured text. Pass [colour, alpha] to get it with transparency (#AARRGGBB).
 *
 * Arguments:
 * Colour [r, g, b] or [r, g, b, a] (alpha ignored) <ARRAY>
 * or [colour, alpha 0-1] <ARRAY>
 *
 * Return Value:
 * "#RRGGBB" or "#AARRGGBB" <STRING>
 *
 * Example:
 * [0.85, 0.52, 0.17] call solar_60th_fnc_uiHex // "#D9852B"
 * [[0.85, 0.52, 0.17], 0.5] call solar_60th_fnc_uiHex // "#80D9852B"
 */
if ((_this select 0) isEqualType []) exitWith {
    _this params ["_color", "_alpha"];
    private _byte = round (((_alpha max 0) min 1) * 255);
    private _digits = "0123456789ABCDEF";
    "#" + (_digits select [floor (_byte / 16), 1]) + (_digits select [_byte mod 16, 1])
        + (((_color select [0, 3]) call BIS_fnc_colorRGBtoHTML) select [1])
};

(_this select [0, 3]) call BIS_fnc_colorRGBtoHTML
