/*
 * Fills a listbox. Updates rows in place if the count is the same so scroll/selection don't reset.
 *
 * Arguments:
 * 0: Listbox <CONTROL>
 * 1: Rows: [[text, colour, right text, right colour, value], ...] <ARRAY>
 *
 * Return Value:
 * None
 */
params ["_ctrl", "_rows"];

private _rebuild = lbSize _ctrl != count _rows;
if (_rebuild) then {lbClear _ctrl};

{
    _x params ["_text", "_color", ["_right", ""], ["_rightColor", [1, 1, 1, 1]], ["_value", 0]];
    private _index = _forEachIndex;
    if (_rebuild) then {
        _index = _ctrl lbAdd _text;
    } else {
        _ctrl lbSetText [_index, _text];
    };
    _ctrl lbSetColor [_index, _color];
    _ctrl lbSetSelectColor [_index, _color];
    _ctrl lbSetTextRight [_index, _right];
    _ctrl lbSetColorRight [_index, _rightColor];
    _ctrl lbSetSelectColorRight [_index, _rightColor];
    _ctrl lbSetValue [_index, _value];
} forEach _rows;
