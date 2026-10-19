/*
 * Footer strip along the bottom of a panel, inside its brackets: 60TH // SD on the left in the header colour at 50%,
 * the panel's name in Aurebesh on the right in the accent at 75%. Call it at the bottom of the content.
 *
 * Arguments:
 * 0: Text control <CONTROL>
 * 1: Left <NUMBER>
 * 2: Top <NUMBER>
 * 3: Width <NUMBER>
 * 4: Caption, written in Aurebesh <STRING>
 * 5: Header colour [r, g, b(, a)] <ARRAY>
 * 6: Accent colour [r, g, b(, a)] <ARRAY>
 * 7: Left text size <NUMBER>
 * 8: Caption text size <NUMBER>
 *
 * Return Value:
 * Height <NUMBER>
 */
params ["_ctrl", "_left", "_top", "_width", "_caption", "_header", "_accent", "_sizeLeft", "_sizeRight"];

[
    _ctrl,
    format [
        "<t size='%1' font='PuristaLight' color='%2'>60TH // SD</t><t size='%3' align='right' font='ls_aurebesh' color='%4'>%5</t>",
        _sizeLeft, [_header, 0.5] call solar_60th_fnc_uiHex, _sizeRight, [_accent, 0.75] call solar_60th_fnc_uiHex, _caption
    ],
    _left, _top, _width
] call solar_60th_fnc_uiSetText
