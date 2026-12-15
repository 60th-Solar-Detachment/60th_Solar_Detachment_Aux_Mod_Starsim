/*
 * Status line message, or chat if the menu's closed.
 *
 * Arguments:
 * 0: Message <STRING>
 * 1: Good news (accent) or a problem (warning colour) <BOOL> (default: true)
 */
params ["_text", ["_ok", true]];

private _display = uiNamespace getVariable ["solar_60th_spawner_dialog", displayNull];
if (isNull _display) exitWith {
    systemChat format ["[60th Spawner] %1", _text];
};

private _color = if (_ok) then {
    missionNamespace getVariable ["solar_60th_hud_colorText", [0.87, 0.87, 0.87, 1]]
} else {
    missionNamespace getVariable ["solar_60th_hud_colorWarning", [0.9, 0.3, 0.3, 1]]
};
(_display displayCtrl 500) ctrlSetStructuredText parseText format [
    "<t color='%2'>%1</t>", _text call solar_60th_fnc_uiEscape, (_color select [0, 3]) call solar_60th_fnc_uiHex
];
