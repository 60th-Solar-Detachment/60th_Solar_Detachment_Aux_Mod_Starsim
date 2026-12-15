/*
 * Opens the spawner menu. Closes itself if you walk off or go down.
 *
 * Arguments:
 * 0: Terminal <OBJECT>
 *
 * Return Value:
 * Opened <BOOL>
 */
params ["_terminal"];

if (dialog || {isNull _terminal} || {!alive player}) exitWith {false};
private _type = getText (configOf _terminal >> "solar_60th_spawner_type");
private _vehicles = [_type] call solar_60th_fnc_spawnerVehicles;

solar_60th_spawner_terminal = _terminal;
solar_60th_spawner_selected = "";

if (!createDialog "solar_60th_RscSpawnerDialog") exitWith {false};
private _display = uiNamespace getVariable ["solar_60th_spawner_dialog", displayNull];
if (isNull _display) exitWith {false};

// HUD frame colours
private _accent = (missionNamespace getVariable ["solar_60th_hud_colorAccent", [0.85, 0.52, 0.17, 1]]) select [0, 3];
private _background = (missionNamespace getVariable ["solar_60th_hud_colorBackground", [0.08, 0.08, 0.08, 1]]) select [0, 3];
private _accentHex = _accent call solar_60th_fnc_uiHex;
(_display displayCtrl 90) ctrlSetBackgroundColor (_background + [0.92]);
(_display displayCtrl 91) ctrlSetBackgroundColor (_accent + [0.08]);
(_display displayCtrl 92) ctrlSetBackgroundColor (_accent + [1]);
{(_display displayCtrl _x) ctrlSetBackgroundColor (_accent + [0.9])} forEach [102, 200, 300];
{(_display displayCtrl _x) ctrlSetBackgroundColor (_accent + [0.45])} forEach [94, 95];

(_display displayCtrl 100) ctrlSetStructuredText parseText format [
    "<t font='PuristaBold'>%1 VEHICLE SPAWNER</t>", toUpper _type
];
(_display displayCtrl 101) ctrlSetStructuredText parseText format [
    "<t align='right' color='%2'>%1 AVAILABLE</t>", count _vehicles, _accentHex
];

// grouped by subcategory, header rows have no class
private _list = _display displayCtrl 201;
private _lastSubcategory = "";
{
    _x params ["_subcategory", "_name", "_class"];
    if (_subcategory != _lastSubcategory) then {
        _lastSubcategory = _subcategory;
        private _header = _list lbAdd toUpper _subcategory;
        _list lbSetColor [_header, _accent + [1]];
        _list lbSetData [_header, ""];
    };
    private _row = _list lbAdd ("    " + _name);
    _list lbSetData [_row, _class];
} forEach _vehicles;

// Corner brackets: the window, the list and the preview
[_display, ctrlPosition (_display displayCtrl 90), _accent + [1], 0.025] call solar_60th_fnc_hudBrackets;
[_display, ctrlPosition _list, _accent + [1], 0.012] call solar_60th_fnc_hudBrackets;
[_display, ctrlPosition (_display displayCtrl 93), _accent + [1], 0.02, 0.004] call solar_60th_fnc_hudBrackets;

if (_vehicles isEqualTo []) then {
    ["No 60th vehicles of this kind are loaded.", false] call solar_60th_fnc_spawnerStatus;
} else {
    _list lbSetCurSel 1; // the first vehicle, under the first header
    ["Pick a vehicle and press Spawn, or double click it.", true] call solar_60th_fnc_spawnerStatus;
};

// Close when you walk away or go down
[{
    params ["_args", "_handle"];
    _args params ["_display", "_terminal"];
    if (isNull _display) exitWith {[_handle] call CBA_fnc_removePerFrameHandler};
    if (!alive player || {isNull _terminal} || {player distance _terminal > 8} || {player getVariable ["ACE_isUnconscious", false]}) then {
        _display closeDisplay 2;
        [_handle] call CBA_fnc_removePerFrameHandler;
    };
}, 0.5, [_display, _terminal]] call CBA_fnc_addPerFrameHandler;

true
