/*
 * Where a HUD element sits, from Arma's layout editor (Options > Game > Layout). Every 60th HUD element is registered
 * in CfgUIGrids; the editor saves what the player sets in their profile as IGUI_<name>_X / _Y / _W / _H.
 * Anything not saved falls back to the element's default from the CfgUIGrids preset (worked out once per mission).
 *
 * Elements: solar_60th_hud_compass_grid, solar_60th_hud_radar_grid, solar_60th_hud_weapon_grid,
 *           solar_60th_hud_cam_grid, solar_60th_medScanner_grid, solar_60th_mineDetector_grid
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
    private _preset = getArray (configFile >> "CfgUIGrids" >> "IGUI" >> "Presets" >> "Arma3" >> "Variables" >> _name);
    _defaults set [_name, (_preset select 0) apply {call compile _x}];
    solar_60th_hud_layoutDefaults = _defaults;
};
private _default = _defaults get _name;

private _layout = [];
{
    _layout pushBack (profileNamespace getVariable [format ["IGUI_%1_%2", _name, _x], _default select _forEachIndex]);
} forEach ["X", "Y", "W", "H"];
_layout
