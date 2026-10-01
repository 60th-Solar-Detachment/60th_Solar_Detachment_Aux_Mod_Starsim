/*
 * Opens the Med Scanner interface, or closes it if it's already open. Doctors only: needs a medic helmet and the
 * advanced tier (solar_60th_fnc_medScannerTier). Field medics get a notice instead.
 * Opens on the given unit, otherwise the HUD's priority casualty, otherwise yourself.
 * Called by the Open Scanner keybind (fn_medScannerInit), and the same key closes it again.
 *
 * Arguments:
 * 0: Unit to scan <OBJECT> (default: objNull)
 *
 * Return Value:
 * Opened or closed <BOOL>
 */
params [["_target", objNull, [objNull]]];

private _open = uiNamespace getVariable ["solar_60th_medScanner_dialog", displayNull];
if (!isNull _open) exitWith {
    _open closeDisplay 2;
    true
};

private _unit = call CBA_fnc_currentUnit;
if (dialog || {!alive _unit} || {!isNull curatorCamera}) exitWith {false};
private _tier = [_unit] call solar_60th_fnc_medScannerTier;
if (_tier < 2) exitWith {
    if (_tier == 1) then {
        [["MED-FLD", 1.2, (solar_60th_medScanner_colorAccent select [0, 3]) + [1]], ["Full scanner needs doctor clearance"]] call CBA_fnc_notify;
    };
    false
};

if (isNull _target) then {_target = missionNamespace getVariable ["solar_60th_medScanner_priority", objNull]};
if (isNull _target) then {_target = _unit};
solar_60th_medScanner_target = _target;
if (isNil "solar_60th_medScanner_bodyPart") then {solar_60th_medScanner_bodyPart = 1}; // torso
solar_60th_medScanner_dialogMembers = [];
solar_60th_medScanner_dialogNext = 0;

if (!createDialog "solar_60th_RscMedScannerDialog") exitWith {false};
private _display = uiNamespace getVariable ["solar_60th_medScanner_dialog", displayNull];
if (isNull _display) exitWith {false};
_display setVariable ["solar_60th_medScanner_openedAt", diag_tickTime];

// Frame colours from the addon options: header tabs, the rules off them, tile labels
private _accent = solar_60th_medScanner_colorAccent select [0, 3];
private _header = (solar_60th_medScanner_colorHeader select [0, 3]) + [1];
(_display displayCtrl 90) ctrlSetBackgroundColor ((solar_60th_medScanner_colorBackground select [0, 3]) + [0.92]);
(_display displayCtrl 91) ctrlSetBackgroundColor (_accent + [0.08]);
(_display displayCtrl 92) ctrlSetBackgroundColor (_accent + [1]);
{(_display displayCtrl _x) ctrlSetBackgroundColor (_accent + [0.9])} forEach [103, 200, 500, 510, 520];
{(_display displayCtrl _x) ctrlSetBackgroundColor (_accent + [0.45])} forEach [95, 96, 97, 98];
{(_display displayCtrl _x) ctrlSetTextColor _header} forEach [410, 411, 412, 413, 414, 415];

// Corner brackets: the window, the lists, the body and each vitals tile
private _bracketColor = _accent + [1];
[_display, ctrlPosition (_display displayCtrl 90), _bracketColor, 0.025] call solar_60th_fnc_hudBrackets;
{
    [_display, ctrlPosition (_display displayCtrl _x), _bracketColor, 0.012] call solar_60th_fnc_hudBrackets;
} forEach [201, 501, 511, 521];
(ctrlPosition (_display displayCtrl 93)) params ["_bodyX", "_bandY", "_bodyW", "_bandH"];
private _bodyTop = _bandY + _bandH + 2 * pixelH;
private _bodyBottom = (ctrlPosition (_display displayCtrl 310)) select 1;
[_display, [_bodyX, _bodyTop, _bodyW, _bodyBottom - _bodyTop], _accent + [0.6], 0.015] call solar_60th_fnc_hudBrackets;
for "_idc" from 400 to 405 do {
    [_display, ctrlPosition (_display displayCtrl _idc), _accent + [0.8], 0.008] call solar_60th_fnc_hudBrackets;
};
{
    _x params ["_idc", "_text"];
    (_display displayCtrl _idc) ctrlSetText _text;
} forEach [
    [410, "HEART RATE"],
    [411, "BLOOD PRESSURE"],
    [412, "SpO2"],
    [413, "RESP RATE"],
    [414, "TEMPERATURE"],
    [415, "BLOOD VOLUME"]
];

// The Open Scanner key closes it again. Ignores key repeat from the press that opened it
_display displayAddEventHandler ["KeyDown", {
    params ["_display", "_key", "_shift", "_ctrl", "_alt"];
    if (diag_tickTime < (_display getVariable ["solar_60th_medScanner_openedAt", 0]) + 0.3) exitWith {false};
    private _keybind = ["60th Solar Detachment", "solar_60th_medScanner_open"] call CBA_fnc_getKeybind;
    if (isNil "_keybind") exitWith {false};
    (_keybind select 5) params ["_bindKey", "_modifiers"];
    if (_key == _bindKey && {_modifiers isEqualTo [_shift, _ctrl, _alt]}) exitWith {
        _display closeDisplay 2;
        true
    };
    false
}];

// Live refresh while open
[{
    params ["", "_handle"];
    if (isNull (uiNamespace getVariable ["solar_60th_medScanner_dialog", displayNull])) exitWith {
        [_handle] call CBA_fnc_removePerFrameHandler;
    };
    if (diag_tickTime < solar_60th_medScanner_dialogNext) exitWith {};
    solar_60th_medScanner_dialogNext = diag_tickTime + 0.5;
    call solar_60th_fnc_medScannerDialog;
}, 0] call CBA_fnc_addPerFrameHandler;

true
