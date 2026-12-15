/*
 * Main HUD update, 5Hz from hudInit. Shows with a HUD helmet, hides on binos.
 * Sets up shared stuff (controls, colours, sizes, squad), runs the helmet cam, then calls
 * hudRadar, hudNotify, hudWeapon and hudCamFeed. Per frame stuff goes to hudFrame via solar_60th_hud_frame.
 */
private _unit = call CBA_fnc_currentUnit;
private _layer = "solar_60th_hud";
private _display = uiNamespace getVariable ["solar_60th_hud_display", displayNull];
private _dialogOpen = !isNull (uiNamespace getVariable ["solar_60th_hud_camDialog", displayNull]);

private _show = solar_60th_hud_enabled
    && {!solar_60th_hud_hidden}
    && {[_unit] call solar_60th_fnc_hudCanUse}
    && {alive _unit}
    && {!(_unit getVariable ["ACE_isUnconscious", false])}
    && {isNull curatorCamera}
    && {!visibleMap}
    && {!_dialogOpen};

// binos: hide ours, bring back vanilla for the range readout. DUI stays hidden
private _binocular = binocular _unit;
private _inBinoculars = _binocular != "" && {cameraView == "GUNNER"} && {currentWeapon _unit == _binocular};
// turret seats: no weapon panel, keep vanilla info
private _useWeapon = isNull objectParent _unit || {_unit call CBA_fnc_canUseWeapon};
[_show, _inBinoculars, _useWeapon] call solar_60th_fnc_hudHideOthers;
if (_inBinoculars) then {_show = false};

// hide TFAR's TX hint while our status panel's up (unless they turned on Transmit Notification)
if (!isNil "TFAR_showTransmittingHint") then {
    TFAR_showTransmittingHint = (["TFAR_showTransmittingHint"] call CBA_settings_fnc_get)
        && {solar_60th_hud_tfarHint || {!(_show && solar_60th_hud_notifications)}};
};

// helmet cam, only while the feed or menu is up
private _camTarget = missionNamespace getVariable ["solar_60th_hud_camTarget", objNull];
// respawn = new unit, so find them again by UID
if (alive _camTarget) then {
    private _uid = getPlayerUID _camTarget;
    if (_uid != "") then {solar_60th_hud_camTargetUID = _uid};
} else {
    private _uid = missionNamespace getVariable ["solar_60th_hud_camTargetUID", ""];
    if (_uid != "") then {
        private _squad = units group _unit;
        private _index = _squad findIf {alive _x && {getPlayerUID _x == _uid}};
        if (_index != -1) then {
            _camTarget = _squad select _index;
            solar_60th_hud_camTarget = _camTarget;
        };
    };
};
private _watch = [objNull, _camTarget] select (_dialogOpen || _show);
solar_60th_hud_camStatus = [_watch, solar_60th_hud_camViewMode] call solar_60th_fnc_hudCamera;

if (!_show) exitWith {
    solar_60th_hud_frame = createHashMap;
    if (!isNull _display) then {
        _layer cutText ["", "PLAIN"];
        uiNamespace setVariable ["solar_60th_hud_display", displayNull];
    };
};

if (isNull _display) then {
    _layer cutRsc ["solar_60th_RscHud", "PLAIN", -1, false];
    _display = uiNamespace getVariable ["solar_60th_hud_display", displayNull];
};
if (isNull _display) exitWith {};

private _controls = _display getVariable ["solar_60th_hud_controls", createHashMap];
if (count _controls == 0) then {
    _controls = [_display] call solar_60th_fnc_hudCreate;
};

// Shared UI building blocks (equipment\UI)
private _fnc_hex = solar_60th_fnc_uiHex;
private _fnc_rgba = solar_60th_fnc_uiRGBA;
private _fnc_escape = solar_60th_fnc_uiEscape;
private _fnc_setText = solar_60th_fnc_uiSetText;
private _fnc_setBox = solar_60th_fnc_uiSetBox;
private _fnc_setPicture = solar_60th_fnc_uiSetPicture;

// Colours
private _accent = solar_60th_hud_colorAccent;
private _headerHex = solar_60th_hud_colorHeader call _fnc_hex;
private _textHex = solar_60th_hud_colorText call _fnc_hex;
private _warningHex = solar_60th_hud_colorWarning call _fnc_hex;
private _teamColors = createHashMapFromArray [
    ["MAIN", solar_60th_hud_colorText select [0, 3]],
    ["RED", [0.9, 0.3, 0.3]],
    ["GREEN", [0.35, 0.8, 0.35]],
    ["BLUE", [0.35, 0.6, 0.95]],
    ["YELLOW", [0.95, 0.85, 0.3]]
];

// footer, returns height
private _fnc_footer = {
    params ["_prefix", "_left", "_top", "_width", "_caption"];
    [
        _controls get (_prefix + "Aure"), _left, _top, _width, _caption,
        solar_60th_hud_colorHeader, _accent, _s * 0.5, _s * 0.6
    ] call solar_60th_fnc_uiFooter
};
// panel frame
private _fnc_frame = {
    params ["_prefix", "_left", "_top", "_width", "_height"];
    [
        _controls get (_prefix + "Bg"), _controls get (_prefix + "Scan"), _controls get (_prefix + "Rule"),
        _controls get (_prefix + "Brackets"), [_left, _top, _width, _height],
        solar_60th_hud_colorBackground, _accent, 0.012 * _s
    ] call solar_60th_fnc_uiPanel;
};
// header tab
private _fnc_tab = {
    params ["_prefix", "_left", "_top", "_label"];
    [
        _controls get (_prefix + "Tab"), _controls get (_prefix + "TabText"), [_left, _top, _tabW, _tabH], _label, _accent, _s * 0.7
    ] call solar_60th_fnc_uiTab;
};
// hide all controls with a prefix
private _fnc_hide = {
    params ["_prefix"];
    (((keys _controls) select {(_x find _prefix) == 0}) apply {_controls get _x}) call solar_60th_fnc_uiHide;
};

private _s = solar_60th_hud_scale;
private _aspect = pixelH / pixelW; // x units to y units for the same number of pixels
private _pad = 0.006 * _s;
private _gap = 0.004 * _s;
private _stripW = 0.0035; // clear of the brackets
private _tabW = 0.08 * _s;
private _tabH = 0.028 * _s;
private _pulse = (floor (diag_tickTime * 2)) mod 2 == 0;
private _screenMargin = 0.005 * safeZoneW;
// layout editor positions (hudLayout)

private _frame = createHashMap;
_frame set ["unit", _unit];
_frame set ["compass", solar_60th_hud_compass];
// read here at 5Hz, not every frame
_frame set ["compassLayout", "solar_60th_hud_compass_grid" call solar_60th_fnc_hudLayout];

// [unit, colour, down]
private _group = group _unit;
private _leader = leader _group;
private _medic = [_unit] call solar_60th_fnc_hudIsMedic;
private _squad = (units _group) select {alive _x} apply {
    private _color = _teamColors getOrDefault [assignedTeam _x, _teamColors get "MAIN"];
    [_x, _color, _medic && {_x getVariable ["ACE_isUnconscious", false]}]
};
_frame set ["squad", _squad];

// The panels, one function each. They use the locals above
private _radarPos = call solar_60th_fnc_hudRadar;
call solar_60th_fnc_hudNotify;
call solar_60th_fnc_hudWeapon;
call solar_60th_fnc_hudCamFeed;

solar_60th_hud_frame = _frame;
