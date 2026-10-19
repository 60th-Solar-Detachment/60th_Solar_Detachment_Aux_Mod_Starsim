/*
 * Sets a structured text control's text and position, fits its height to the text and shows it.
 * The text and its height are remembered on the control, so when the same text comes in at the same width (most
 * refreshes) only the position is updated: parsing and measuring text is the expensive part.
 *
 * Arguments:
 * 0: Control <CONTROL>
 * 1: Structured text <STRING>
 * 2: Left <NUMBER>
 * 3: Top <NUMBER>
 * 4: Width <NUMBER>
 *
 * Return Value:
 * Height <NUMBER>
 */
params ["_ctrl", "_text", "_left", "_top", "_width"];

(_ctrl getVariable ["solar_60th_ui_text", []]) params [["_oldText", ""], ["_oldWidth", -1], ["_height", 0]];
if (_text isNotEqualTo _oldText || {_width != _oldWidth}) then {
    _ctrl ctrlSetStructuredText parseText _text;
    _ctrl ctrlSetPosition [_left, _top, _width, 1];
    _ctrl ctrlCommit 0;
    _height = ctrlTextHeight _ctrl;
    _ctrl setVariable ["solar_60th_ui_text", [_text, _width, _height]];
};

_ctrl ctrlSetPosition [_left, _top, _width, _height];
_ctrl ctrlCommit 0;
_ctrl ctrlShow true;
_height
