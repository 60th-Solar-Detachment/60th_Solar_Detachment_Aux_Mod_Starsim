/*
 * Header tab: a solid accent block with a short code in dark letters, centred (SQD-NET, MED-ADV, MIN-DET...).
 *
 * Arguments:
 * 0: Tab box <CONTROL>
 * 1: Tab text <CONTROL>
 * 2: Area [x, y, w, h] <ARRAY>
 * 3: Label <STRING>
 * 4: Colour [r, g, b(, a)] <ARRAY>
 * 5: Text size <NUMBER>
 *
 * Return Value:
 * None
 */
params ["_tab", "_text", "_area", "_label", "_color", "_size"];
_area params ["_left", "_top", "_width", "_height"];

[_tab, [_color, 0.9] call solar_60th_fnc_uiRGBA, _area] call solar_60th_fnc_uiSetBox;
private _textH = [
    _text, format ["<t size='%1' align='center' font='PuristaBold' color='#141414'>%2</t>", _size, _label], _left, _top, _width
] call solar_60th_fnc_uiSetText;
_text ctrlSetPosition [_left, _top + (_height - _textH) / 2, _width, _textH];
_text ctrlCommit 0;
