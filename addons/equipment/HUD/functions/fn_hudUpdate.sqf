/*
 * Shows, hides and refreshes the 60th HUD. Called 5 times a second by the loop in fn_hudInit.
 * Only shows while wearing a helmet with solar_60th_hud = 1 (solar_60th_fnc_hudCanUse), and hides while looking
 * through binoculars. Downed squad members only show as DOWN to medics (solar_60th_fnc_hudIsMedic).
 * Sets up what every panel shares (controls, colours, sizes, the squad), runs the helmet cam, calls each panel's
 * function (hudRadar, hudNotify, hudWeapon, hudCamFeed) and hands the compass and radar what they need to draw every
 * frame (solar_60th_hud_frame, drawn by solar_60th_fnc_hudFrame).
 *
 * Clone helmet style: every panel sits in accent corner brackets with an accent header tab.
 *
 * Radar:   [SQD-NET] <callsign> ... <n> DOWN
 *          Heading-up scope with a glowing disc, a heading dial and your view cone, squad members as arrows in their
 *          fireteam colour pointing where they face, and a squad list beside it: name, SL / MED tags, distance, DOWN
 * Notify:  [NTF-SYS] STATUS, then your SR and LR radio channels (TFAR), the wrist rocket while wearing the ARC vest
 *          (READY / EMPTY, spares, fire key or reload key), then a row per entry in the helmet's
 *          solar_60th_hud_notify[] with a four cell meter (green, yellow, red, black) with the state in effect lit
 *          (Airborne: the airborne condition). Sits on top of the radar until moved
 * Weapon:  [WPN-SYS] <slot> ........ [ <fire mode> ]
 *          <weapon>
 *          <ammo> / <capacity> .... <n> MAGS, with an ammo bar
 *          ZERO <m>  //  <grenade> x<n>
 *          STOWED <second primary> ......... [<swap key>] (Two Primary Weapons, while one is stowed)
 * Camera:  [HLM-CAM] <live dot> <name> ..... <distance>, then their helmet cam feed, or why there isn't one.
 *          Bottom right corner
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

// Looking through binoculars: the 60th HUD steps aside and vanilla info comes back for their bearing and distance
// readout. DUI stays hidden
private _binocular = binocular _unit;
private _inBinoculars = _binocular != "" && {cameraView == "GUNNER"} && {currentWeapon _unit == _binocular};
// In a vehicle seat that can't use your own weapons the weapon panel is off, so vanilla info stays for the turret
private _useWeapon = isNull objectParent _unit || {_unit call CBA_fnc_canUseWeapon};
[_show, _inBinoculars, _useWeapon] call solar_60th_fnc_hudHideOthers;
if (_inBinoculars) then {_show = false};

// TFAR's transmitting hint steps aside while the Status panel shows your transmissions, and comes back (if the player
// has it on) whenever the panel is gone. The TFAR Transmit Notification option keeps it on alongside the panel
if (!isNil "TFAR_showTransmittingHint") then {
    TFAR_showTransmittingHint = (["TFAR_showTransmittingHint"] call CBA_settings_fnc_get)
        && {solar_60th_hud_tfarHint || {!(_show && solar_60th_hud_notifications)}};
};

// Helmet cam: runs while the feed is on the HUD or the Squad Cameras menu is open
private _camTarget = missionNamespace getVariable ["solar_60th_hud_camTarget", objNull];
// Follow the watched player through a respawn: their new body is a new unit, so find them again in your squad by
// player ID. Feed Off clears the ID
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

// Footer strip inside a panel's brackets (60TH // SD, the panel's name in Aurebesh). Returns its height
private _fnc_footer = {
    params ["_prefix", "_left", "_top", "_width", "_caption"];
    [
        _controls get (_prefix + "Aure"), _left, _top, _width, _caption,
        solar_60th_hud_colorHeader, _accent, _s * 0.5, _s * 0.6
    ] call solar_60th_fnc_uiFooter
};
// Panel frame: background, holo scan line, accent rule and corner brackets
private _fnc_frame = {
    params ["_prefix", "_left", "_top", "_width", "_height"];
    [
        _controls get (_prefix + "Bg"), _controls get (_prefix + "Scan"), _controls get (_prefix + "Rule"),
        _controls get (_prefix + "Brackets"), [_left, _top, _width, _height],
        solar_60th_hud_colorBackground, _accent, 0.012 * _s
    ] call solar_60th_fnc_uiPanel;
};
// Header tab: the panel's code in dark letters on an accent block (SQD-NET, WPN-SYS, HLM-CAM)
private _fnc_tab = {
    params ["_prefix", "_left", "_top", "_label"];
    [
        _controls get (_prefix + "Tab"), _controls get (_prefix + "TabText"), [_left, _top, _tabW, _tabH], _label, _accent, _s * 0.7
    ] call solar_60th_fnc_uiTab;
};
// Hides every control of a part, by key prefix ("radar", "weapon", "cam")
private _fnc_hide = {
    params ["_prefix"];
    (((keys _controls) select {(_x find _prefix) == 0}) apply {_controls get _x}) call solar_60th_fnc_uiHide;
};

private _s = solar_60th_hud_scale;
private _aspect = pixelH / pixelW; // x units to y units for the same number of pixels
private _pad = 0.006 * _s;
private _gap = 0.004 * _s;
private _stripW = 0.0035; // inset from a panel's left edge, clear of the corner brackets
private _tabW = 0.08 * _s;
private _tabH = 0.028 * _s;
private _pulse = (floor (diag_tickTime * 2)) mod 2 == 0;
private _screenMargin = 0.005 * safeZoneW;
// Positions come from the layout editor (Options > Game > Layout), see solar_60th_fnc_hudLayout

private _frame = createHashMap;
_frame set ["unit", _unit];
_frame set ["compass", solar_60th_hud_compass];
// Read from the layout editor here, five times a second, instead of every frame
_frame set ["compassLayout", "solar_60th_hud_compass_grid" call solar_60th_fnc_hudLayout];

// Squad: [unit, colour, down]. Only medics see who is down (solar_60th_fnc_hudIsMedic)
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
