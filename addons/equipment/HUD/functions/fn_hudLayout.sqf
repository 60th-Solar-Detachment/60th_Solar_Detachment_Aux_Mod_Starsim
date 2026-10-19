/*
 * Where a HUD element sits, from Arma's layout editor (Options > Game > Layout, "60th Solar Detachment" category).
 * Every 60th HUD element is registered in CfgUIGrids >> solar_60th; the editor saves what the player sets in their
 * profile as solar_60th_<name>_X / _Y / _W / _H (IGUI_<name>_... from before the 60th had its own category is still read).
 * Anything not saved falls back to the element's default from the CfgUIGrids preset (worked out once per mission).
 *
 * Elements: solar_60th_hud_compass_grid, solar_60th_hud_radar_grid, solar_60th_hud_notify_grid,
 *           solar_60th_hud_weapon_grid, solar_60th_hud_cam_grid, solar_60th_medScanner_grid,
 *           solar_60th_mineDetector_grid
 *
 * Arguments:
 * 0: Element name <STRING>
 *
 * Return Value:
 * [x, y, w, h] in screen coordinates <ARRAY>
 */
params ["_name"];

private _defaults = missionNamespace getVariable ["solar_60th_hud_layoutDefaults", createHashMap];
if !(_name in _defaults) then {
    private _preset = getArray (configFile >> "CfgUIGrids" >> "solar_60th" >> "Presets" >> "Arma3" >> "Variables" >> _name);
    _defaults set [_name, (_preset select 0) apply {call compile _x}];
    solar_60th_hud_layoutDefaults = _defaults;
};
private _default = _defaults get _name;

private _layout = [];
{
    private _old = profileNamespace getVariable [format ["IGUI_%1_%2", _name, _x], _default select _forEachIndex];
    _layout pushBack (profileNamespace getVariable [format ["solar_60th_%1_%2", _name, _x], _old]);
} forEach ["X", "Y", "W", "H"];

// The editor saves 0,0,0,0 for anything that was never moved
if (_layout isEqualTo [0, 0, 0, 0]) then {_layout = +_default};
_layout
