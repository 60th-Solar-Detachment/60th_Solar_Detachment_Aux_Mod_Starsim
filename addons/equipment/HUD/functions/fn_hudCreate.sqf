/*
 * Creates the 60th HUD's controls on the display. Called once per display by solar_60th_fnc_hudUpdate.
 * Later controls draw on top, so each part is created back to front.
 *
 * Arguments:
 * 0: HUD display <DISPLAY>
 *
 * Return Value:
 * Controls <HASHMAP>, keys prefixed by part:
 *   compass: compassBg, compassLine, compassTicks (37), compassLabels (9), compassMembers (12), compassWp, compassWpLabel,
 *            compassCaret, compassReadoutBg, compassReadout
 *   radar:   radarBg, radarStrip, radarTitle, radarScope, radarAxisV, radarAxisH, radarRing (4), radarRangeLabel,
 *            radarBlips (12 arrows), radarYou, radarList
 *   weapon:  weaponBg, weaponStrip, weaponName, weaponAmmo, weaponBar (30), weaponDivider, weaponInfo
 *   camera:  camBg, camStrip, camFeed, camTitle, camStatus, camDot
 */
params ["_display"];

private _fnc_make = {
    params ["_class", ["_count", 1]];
    private _ctrls = [];
    for "_i" from 1 to _count do {
        private _ctrl = _display ctrlCreate [_class, -1];
        _ctrl ctrlShow false;
        _ctrls pushBack _ctrl;
    };
    [_ctrls, _ctrls select 0] select (_count == 1)
};
private _box = "solar_60th_hud_box";
private _text = "solar_60th_hud_text";
private _picture = "solar_60th_hud_picture";

private _controls = createHashMap;
{
    _x params ["_key", "_class", ["_count", 1]];
    _controls set [_key, [_class, _count] call _fnc_make];
} forEach [
    ["compassBg", _box],
    ["compassLine", _box],
    ["compassTicks", _box, 37],
    ["compassLabels", _text, 9],
    ["compassMembers", _box, 12],
    ["compassWp", _box],
    ["compassWpLabel", _text],
    ["compassCaret", _box],
    ["compassReadoutBg", _box],
    ["compassReadout", _text],

    ["radarBg", _box],
    ["radarStrip", _box],
    ["radarTitle", _text],
    ["radarScope", _box],
    ["radarAxisV", _box],
    ["radarAxisH", _box],
    ["radarRing", _box, 4],
    ["radarRangeLabel", _text],
    ["radarBlips", _picture, 12],
    ["radarYou", _picture],
    ["radarList", _text],

    ["weaponBg", _box],
    ["weaponStrip", _box],
    ["weaponName", _text],
    ["weaponAmmo", _text],
    ["weaponBar", _box, 30],
    ["weaponDivider", _box],
    ["weaponInfo", _text],

    ["camBg", _box],
    ["camStrip", _box],
    ["camFeed", _picture],
    ["camTitle", _text],
    ["camStatus", _text],
    ["camDot", _box]
];

private _arrow = "\A3\ui_f\data\map\markers\military\arrow2_ca.paa";
{_x ctrlSetText _arrow} forEach (_controls get "radarBlips");
(_controls get "radarYou") ctrlSetText _arrow;
(_controls get "camFeed") ctrlSetText "#(argb,1024,512,1)r2t(solar60hudcam,1.0)";

_display setVariable ["solar_60th_hud_controls", _controls];
_controls
