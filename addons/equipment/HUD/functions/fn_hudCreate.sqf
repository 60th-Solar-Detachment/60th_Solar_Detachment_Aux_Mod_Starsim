/*
 * Creates the 60th HUD's controls on the display. Called once per display by solar_60th_fnc_hudUpdate.
 * Later controls draw on top, so each part is created back to front.
 *
 * Arguments:
 * 0: HUD display <DISPLAY>
 *
 * Return Value:
 * Controls <HASHMAP>, keys prefixed by part. Every panel has a frame: Bg, Scan (holo scan line sweeping down it),
 * Rule (accent line along the top), Brackets (8 bars, an L in each corner), Tab and TabText (the accent header tab,
 * e.g. SQD-NET) and Aure (a small Aurebesh caption just outside the panel)
 *   compass: compassBg, compassBrackets (8), compassLine, compassTicks (37), compassLabels (9), compassMembers (12),
 *            compassWp, compassWpLabel, compassCaret, compassPointer, compassReadoutBg, compassReadout
 *   radar:   radar frame, radarTitle, radarDisc, radarSweep, radarDial, radarCone, radarRangeLabel, radarBlips (12 arrows),
 *            radarYou, radarList
 *   notify:  notify frame, notifyTitle, then per row (4): notifyBands (row tint), notifyEdges (left stripe), notifyLabels,
 *            notifyValues (radio rows' channel readout), notifyGlows (glow round the lit cell), and 4 meter cells each:
 *            notifyBorders (16), notifyFills (16)
 *   weapon:  weapon frame, weaponHeader, weaponName, weaponAmmo, weaponBar (30), weaponDivider, weaponInfo, weaponStowed
 *   camera:  cam frame, camFeed, camTitle, camStatus, camDot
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

// A panel's frame, drawn behind its content
private _fnc_frame = {
    params ["_prefix"];
    [
        [_prefix + "Bg", _box],
        [_prefix + "Scan", _box],
        [_prefix + "Rule", _box],
        [_prefix + "Brackets", _box, 8],
        [_prefix + "Tab", _box],
        [_prefix + "TabText", _text],
        [_prefix + "Aure", _text]
    ]
};

private _controls = createHashMap;
{
    _x params ["_key", "_class", ["_count", 1]];
    _controls set [_key, [_class, _count] call _fnc_make];
} forEach ([
    ["compassBg", _box],
    ["compassBrackets", _box, 8],
    ["compassLine", _box],
    ["compassTicks", _box, 37],
    ["compassLabels", _text, 9],
    ["compassMembers", _box, 12],
    ["compassWp", _box],
    ["compassWpLabel", _text],
    ["compassCaret", _box],
    ["compassPointer", _picture],
    ["compassReadoutBg", _box],
    ["compassReadout", _text]
] + ("radar" call _fnc_frame) + [
    ["radarTitle", _text],
    ["radarDisc", _picture],
    ["radarSweep", _picture],
    ["radarDial", _picture],
    ["radarCone", _picture],
    ["radarRangeLabel", _text],
    ["radarBlips", _picture, 12],
    ["radarYou", _picture],
    ["radarList", _text]
] + ("notify" call _fnc_frame) + [
    ["notifyTitle", _text],
    ["notifyBands", _box, 4],
    ["notifyEdges", _box, 4],
    ["notifyLabels", _text, 4],
    ["notifyValues", _text, 4],
    ["notifyGlows", _box, 4],
    ["notifyBorders", _box, 16],
    ["notifyFills", _box, 16]
] + ("weapon" call _fnc_frame) + [
    ["weaponHeader", _text],
    ["weaponName", _text],
    ["weaponAmmo", _text],
    ["weaponBar", _box, 30],
    ["weaponDivider", _box],
    ["weaponInfo", _text],
    ["weaponStowed", _text]
] + ("cam" call _fnc_frame) + [
    ["camFeed", _picture],
    ["camTitle", _text],
    ["camStatus", _text],
    ["camDot", _box]
]);

private _arrow = "\A3\ui_f\data\map\markers\military\arrow2_ca.paa";
{_x ctrlSetText _arrow} forEach (_controls get "radarBlips");
(_controls get "radarYou") ctrlSetText _arrow;
// Radar: glowing disc, a heading dial (rings and 0 / 90 / 180 / 270, turned to north every frame) and your view cone
(_controls get "radarDisc") ctrlSetText "\A3\ui_f\data\igui\cfg\radar\radarBackground_ca.paa";
(_controls get "radarDial") ctrlSetText "\A3\ui_f\data\igui\cfg\radar\radar_ca.paa";
(_controls get "radarCone") ctrlSetText "\A3\ui_f\data\igui\cfg\radar\viewdir_ca.paa";
(_controls get "radarSweep") ctrlSetText "\A3\ui_f\data\igui\cfg\radar\viewdir_ca.paa"; // faint wedge turning round the dial
(_controls get "compassPointer") ctrlSetText "\A3\ui_f\data\map\markers\military\triangle_ca.paa";
(_controls get "camFeed") ctrlSetText "#(argb,1024,512,1)r2t(solar60hudcam,1.0)";

_display setVariable ["solar_60th_hud_controls", _controls];
_controls
