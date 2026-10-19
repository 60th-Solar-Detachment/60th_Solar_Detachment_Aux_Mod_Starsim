/*
 * Opens the Squad Lead Panel, or closes it if it's already open. Called by the Squad Lead Panel keybind
 * (fn_slPanelInit), and the same key closes it again. Needs a helmet with solar_60th_slPanel = 1.
 * Makes the squad rows and the status lights, then refreshes twice a second while open (solar_60th_fnc_slPanelUpdate).
 *
 * Return Value:
 * Opened or closed <BOOL>
 */
private _open = uiNamespace getVariable ["solar_60th_slPanel_display", displayNull];
if (!isNull _open) exitWith {
    _open closeDisplay 1;
    true
};

private _unit = call CBA_fnc_currentUnit;
if (dialog || {!alive _unit} || {!isNull curatorCamera} || {!([_unit] call solar_60th_fnc_slPanelCanUse)}) exitWith {false};

if (!createDialog "solar_60th_RscSlPanel") exitWith {false};
private _display = uiNamespace getVariable ["solar_60th_slPanel_display", displayNull];
if (isNull _display) exitWith {false};
_display setVariable ["solar_60th_slPanel_openedAt", diag_tickTime];

// Frame colours from the HUD addon options: header tabs and the rules off them
private _accent = solar_60th_hud_colorAccent select [0, 3];
(_display displayCtrl 90) ctrlSetBackgroundColor ((solar_60th_hud_colorBackground select [0, 3]) + [0.92]);
(_display displayCtrl 91) ctrlSetBackgroundColor (_accent + [0.08]);
(_display displayCtrl 92) ctrlSetBackgroundColor (_accent + [1]);
{(_display displayCtrl _x) ctrlSetBackgroundColor (_accent + [0.9])} forEach [102, 200, 300];
{(_display displayCtrl _x) ctrlSetBackgroundColor (_accent + [0.45])} forEach [94, 95, 314];

// The same 40 x 25 grid as dialog.hpp
private _gw = ((safeZoneW / safeZoneH) min 1.2) / 40;
private _gh = (((safeZoneW / safeZoneH) min 1.2) / 1.2) / 25;
private _gx = safeZoneX + (safeZoneW - ((safeZoneW / safeZoneH) min 1.2)) / 2;
private _gy = safeZoneY + (safeZoneH - (((safeZoneW / safeZoneH) min 1.2) / 1.2)) / 2;
private _fnc_px = {(_this + 4) * _gw + _gx};
private _fnc_py = {(_this + 2.5) * _gh + _gy};
private _aspect = pixelH / pixelW;

private _fnc_make = {
    params ["_class", "_position"];
    private _ctrl = _display ctrlCreate [_class, -1];
    _ctrl ctrlSetPosition _position;
    _ctrl ctrlCommit 0;
    _ctrl ctrlEnable false; // never takes clicks meant for the buttons
    _ctrl ctrlShow false;
    _ctrl
};
// Status light: a square with a glow (or, for black, a grey outline) around it. Left edge and vertical centre in
// grid units, size in grid heights. Coloured by the update
private _fnc_light = {
    params ["_left", "_centre", "_size"];
    private _dotH = _size * _gh;
    private _dotW = _dotH / _aspect;
    private _dotX = _left call _fnc_px;
    private _dotY = (_centre call _fnc_py) - _dotH / 2;
    [
        ["solar_60th_hud_box", [_dotX - 3 * pixelW, _dotY - 3 * pixelH, _dotW + 6 * pixelW, _dotH + 6 * pixelH]] call _fnc_make,
        ["solar_60th_hud_box", [_dotX, _dotY, _dotW, _dotH]] call _fnc_make
    ]
};

// Squad Status rows: [stripe, name, [[glow, dot, text] per column: ammo, launcher, medical]]
private _rowH = 1.05;
private _rows = [];
for "_i" from 0 to 11 do {
    private _top = 4.3 + _i * _rowH;
    private _stripe = ["solar_60th_hud_box", [8.4 call _fnc_px, _top call _fnc_py, 22.9 * _gw, _rowH * _gh]] call _fnc_make;
    _stripe ctrlSetBackgroundColor [1, 1, 1, [0, 0.03] select (_i mod 2 == 1)];
    private _name = ["solar_60th_hud_dlgText", [8.6 call _fnc_px, _top call _fnc_py, 9.2 * _gw, _rowH * _gh]] call _fnc_make;
    private _cells = [18, 22.5, 27] apply {
        private _cell = [_x + 0.1, _top + _rowH / 2, 0.5] call _fnc_light;
        _cell pushBack (["solar_60th_hud_dlgText", [(_x + 0.9) call _fnc_px, _top call _fnc_py, 3.4 * _gw, _rowH * _gh]] call _fnc_make);
        _cell
    };
    _rows pushBack [_stripe, _name, _cells];
};
_display setVariable ["solar_60th_slPanel_rows", _rows];

// Airborne Status: a light left of each condition button
_display setVariable ["solar_60th_slPanel_lights", [3.4, 6.4, 9.4, 12.4] apply {[9.1, _x + 0.8, 0.8] call _fnc_light}];

// Corner brackets: the window and both columns
[_display, ctrlPosition (_display displayCtrl 90), _accent + [1], 0.025] call solar_60th_fnc_hudBrackets;
[_display, ctrlPosition (_display displayCtrl 93), _accent + [1], 0.012] call solar_60th_fnc_hudBrackets;
[_display, ctrlPosition (_display displayCtrl 96), _accent + [1], 0.012] call solar_60th_fnc_hudBrackets;

// The Squad Lead Panel key closes it again. Ignores key repeat from the press that opened it
_display displayAddEventHandler ["KeyDown", {
    params ["_display", "_key", "_shift", "_ctrl", "_alt"];
    if (diag_tickTime < (_display getVariable ["solar_60th_slPanel_openedAt", 0]) + 0.3) exitWith {false};
    private _keybind = ["60th Solar Detachment", "solar_60th_slPanel_open"] call CBA_fnc_getKeybind;
    if (isNil "_keybind") exitWith {false};
    // Every key it's bound to, not just the first
    if (((_keybind select 8) findIf {_x isEqualTo [_key, [_shift, _ctrl, _alt]]}) != -1) exitWith {
        _display closeDisplay 1;
        true
    };
    false
}];

call solar_60th_fnc_slPanelUpdate;

// Live refresh while open
solar_60th_slPanel_next = diag_tickTime + 0.5;
[{
    params ["", "_handle"];
    if (isNull (uiNamespace getVariable ["solar_60th_slPanel_display", displayNull])) exitWith {
        [_handle] call CBA_fnc_removePerFrameHandler;
    };
    if (diag_tickTime < solar_60th_slPanel_next) exitWith {};
    solar_60th_slPanel_next = diag_tickTime + 0.5;
    call solar_60th_fnc_slPanelUpdate;
}, 0] call CBA_fnc_addPerFrameHandler;

true
