/*
 * Sets structured text + position, fits the height and shows it. Caches text/height on the control so
 * if nothing changed only the position gets updated (parsing/measuring is the slow part).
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
