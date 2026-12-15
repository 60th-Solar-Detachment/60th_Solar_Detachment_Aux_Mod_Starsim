/*
 * Hides/restores vanilla weapon info and DUI to match our HUD. Only acts when the state changes so DUI's own
 * toggle still works while ours is off. Vanilla goes through ACE showHud if ACE is loaded.
 *
 * Arguments:
 * 0: 60th HUD is showing <BOOL>
 * 1: Looking through binoculars <BOOL> (default: false)
 * 2: Can use own weapon <BOOL> (default: true)
 *
 * Return Value:
 * None
 */
params ["_showing", ["_binoculars", false], ["_ownWeapon", true]];

// vanilla info stays on for binos (range readout) and turret seats (our weapon panel is off there)
private _hideVanilla = _showing && {!_binoculars} && {_ownWeapon} && {solar_60th_hud_weapon} && {solar_60th_hud_hideVanilla};
if (_hideVanilla isNotEqualTo (missionNamespace getVariable ["solar_60th_hud_vanillaHidden", false])) then {
    solar_60th_hud_vanillaHidden = _hideVanilla;
    if (!isNil "ace_common_fnc_showHud") then {
        ["solar_60th_hud", [[], [true, false, true, true, true, true, true, true, true, true]] select _hideVanilla] call ace_common_fnc_showHud;
    } else {
        showHUD [true, !_hideVanilla, true, true, true, true, true, true, true, true];
    };
};

// DUI Squad Radar
if (isNil "diwako_dui_main_toggled_off") exitWith {};
private _hideDUI = _showing && {solar_60th_hud_hideDUI};
if (_hideDUI isNotEqualTo (missionNamespace getVariable ["solar_60th_hud_duiHidden", false])) then {
    solar_60th_hud_duiHidden = _hideDUI;
    if (_hideDUI) then {
        solar_60th_hud_duiWasOff = diwako_dui_main_toggled_off;
        diwako_dui_main_toggled_off = true;
    } else {
        diwako_dui_main_toggled_off = missionNamespace getVariable ["solar_60th_hud_duiWasOff", false];
    };
    ["diwako_dui_main_hudToggled", [diwako_dui_main_toggled_off]] call CBA_fnc_localEvent;
};
