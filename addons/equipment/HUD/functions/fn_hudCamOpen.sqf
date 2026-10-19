/*
 * Opens the Squad Cameras menu, or closes it if it's already open. Called by the Squad Cameras keybind (fn_hudInit),
 * and the same key closes it again. Pick a squad member to preview their helmet cam; close the menu and their feed
 * stays in the bottom right of the HUD. Feed Off clears it. Needs a helmet with solar_60th_hud = 1.
 *
 * Return Value:
 * Opened or closed <BOOL>
 */
private _open = uiNamespace getVariable ["solar_60th_hud_camDialog", displayNull];
if (!isNull _open) exitWith {
    _open closeDisplay 1;
    true
};

private _unit = call CBA_fnc_currentUnit;
if (dialog || {!alive _unit} || {!isNull curatorCamera} || {!([_unit] call solar_60th_fnc_hudCanUse)}) exitWith {false};

solar_60th_hud_camMembers = [];
solar_60th_hud_camDialogNext = 0;
solar_60th_hud_nextUpdate = 0; // start the camera straight away

if (!createDialog "solar_60th_RscHudCamDialog") exitWith {false};
private _display = uiNamespace getVariable ["solar_60th_hud_camDialog", displayNull];
if (isNull _display) exitWith {false};
_display setVariable ["solar_60th_hud_openedAt", diag_tickTime];

// Frame colours from the addon options: header tabs and the rules off them
private _accent = solar_60th_hud_colorAccent select [0, 3];
(_display displayCtrl 90) ctrlSetBackgroundColor ((solar_60th_hud_colorBackground select [0, 3]) + [0.92]);
(_display displayCtrl 91) ctrlSetBackgroundColor (_accent + [0.08]);
(_display displayCtrl 92) ctrlSetBackgroundColor (_accent + [1]);
{(_display displayCtrl _x) ctrlSetBackgroundColor (_accent + [0.9])} forEach [102, 200, 300];
{(_display displayCtrl _x) ctrlSetBackgroundColor (_accent + [0.45])} forEach [94, 95];

// Fit the preview to the feed's 2:1 inside its box, centred
private _box = ctrlPosition (_display displayCtrl 93);
_box params ["_boxX", "_boxY", "_boxW", "_boxH"];
private _aspect = pixelH / pixelW;
private _previewW = _boxW;
private _previewH = (_boxW / 2) * _aspect;
if (_previewH > _boxH) then {
    _previewH = _boxH;
    _previewW = (_boxH / _aspect) * 2;
};
private _preview = _display displayCtrl 301;
_preview ctrlSetPosition [_boxX + (_boxW - _previewW) / 2, _boxY + (_boxH - _previewH) / 2, _previewW, _previewH];
_preview ctrlCommit 0;

// Corner brackets: the window, the squad list and the feed
[_display, ctrlPosition (_display displayCtrl 90), _accent + [1], 0.025] call solar_60th_fnc_hudBrackets;
[_display, ctrlPosition (_display displayCtrl 201), _accent + [1], 0.012] call solar_60th_fnc_hudBrackets;
[_display, ctrlPosition _preview, _accent + [1], 0.02, 0.004] call solar_60th_fnc_hudBrackets;

// The Squad Cameras key closes it again. Ignores key repeat from the press that opened it
_display displayAddEventHandler ["KeyDown", {
    params ["_display", "_key", "_shift", "_ctrl", "_alt"];
    if (diag_tickTime < (_display getVariable ["solar_60th_hud_openedAt", 0]) + 0.3) exitWith {false};
    private _keybind = ["60th Solar Detachment", "solar_60th_hud_cams"] call CBA_fnc_getKeybind;
    if (isNil "_keybind") exitWith {false};
    // Every key it's bound to, not just the first
    if (((_keybind select 8) findIf {_x isEqualTo [_key, [_shift, _ctrl, _alt]]}) != -1) exitWith {
        _display closeDisplay 1;
        true
    };
    false
}];

// Live refresh while open
[{
    params ["", "_handle"];
    if (isNull (uiNamespace getVariable ["solar_60th_hud_camDialog", displayNull])) exitWith {
        [_handle] call CBA_fnc_removePerFrameHandler;
        solar_60th_hud_nextUpdate = 0; // put the HUD back straight away
    };
    if (diag_tickTime < solar_60th_hud_camDialogNext) exitWith {};
    solar_60th_hud_camDialogNext = diag_tickTime + 0.25;
    call solar_60th_fnc_hudCamDialog;
}, 0] call CBA_fnc_addPerFrameHandler;

true
