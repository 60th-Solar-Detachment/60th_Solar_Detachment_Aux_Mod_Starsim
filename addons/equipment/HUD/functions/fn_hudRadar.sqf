/*
 * The Radar panel: [SQD-NET] <callsign> ... <n> DOWN, a heading-up scope with your squad as arrows, and the squad
 * list beside it. Hands the frame (solar_60th_fnc_hudFrame) where to draw the blips.
 *
 * Returns: [x, y, w] of the panel for the Notifications panel to sit on, [] while it's off <ARRAY>
 *
 * Runs inside fn_hudUpdate (call) and uses the locals it sets up: _unit, _controls, the colours, sizes, _frame,
 * _squad and the _fnc_ panel helpers.
 */
// Set by fn_hudUpdate
#pragma hemtt ignore_variables ["_accent", "_aspect", "_controls", "_frame", "_gap", "_group", "_headerHex", "_leader", "_pad", "_s", "_screenMargin", "_squad", "_stripW", "_tabH", "_tabW", "_unit", "_warningHex", "_fnc_escape", "_fnc_footer", "_fnc_frame", "_fnc_hex", "_fnc_hide", "_fnc_rgba", "_fnc_setPicture", "_fnc_setText", "_fnc_tab"]
private _radarPos = []; // [x, y, w], for the Notifications panel to sit on
if (solar_60th_hud_radar) then {
    private _range = solar_60th_hud_radarRange;
    ("solar_60th_hud_radar_grid" call solar_60th_fnc_hudLayout) params ["_posX", "_posY"];
    private _sideH = 0.13 * safeZoneH * _s;
    private _sideW = _sideH / _aspect;
    private _listW = 0.1 * safeZoneW * _s;
    private _w = _stripW + _pad + _sideW + _pad + _listW + _pad;
    // Keep it on screen: its width depends on screen shape and scale
    _posX = _posX min (safeZoneX + safeZoneW - _w - _screenMargin);
    _radarPos = [_posX, _posY, _w];
    private _innerX = _posX + _stripW + _pad;

    // Header: SQD-NET tab, then the callsign and how many are down
    private _down = {_x select 2} count _squad;
    ["radar", _innerX, _posY + _pad, "SQD-NET"] call _fnc_tab;
    private _title = format [
        "<t size='%1' font='PuristaMedium' color='%2'>%3</t>",
        _s * 0.85, _headerHex, toUpper ((groupId _group) call _fnc_escape)
    ];
    if (_down > 0) then {
        _title = _title + format ["<t size='%1' align='right' font='PuristaBold' color='%2'>%3 DOWN</t>", _s * 0.8, _warningHex, _down];
    };
    private _titleX = _innerX + _tabW + _gap;
    private _titleW = _w - _stripW - 2 * _pad - _tabW - _gap;
    private _titleH = [_controls get "radarTitle", _title, _titleX, _posY + _pad, _titleW] call _fnc_setText;
    private _rowH = _titleH max _tabH;
    (_controls get "radarTitle") ctrlSetPosition [_titleX, _posY + _pad + (_rowH - _titleH) / 2, _titleW, _titleH];
    (_controls get "radarTitle") ctrlCommit 0;
    private _scopeTop = _posY + _pad + _rowH + _gap;

    // Scope: glowing disc, the heading dial (turned to north by the frame) and your view cone
    private _scopeX = _innerX;
    private _ox = _scopeX + _sideW / 2;
    private _oy = _scopeTop + _sideH / 2;
    [_controls get "radarDisc", [_accent, 0.12] call _fnc_rgba, [_scopeX, _scopeTop, _sideW, _sideH]] call _fnc_setPicture;
    [_controls get "radarSweep", [_accent, 0.14] call _fnc_rgba, [_scopeX, _scopeTop, _sideW, _sideH]] call _fnc_setPicture;
    [_controls get "radarDial", [_accent, 0.6] call _fnc_rgba, [_scopeX, _scopeTop, _sideW, _sideH]] call _fnc_setPicture;
    [_controls get "radarCone", [_accent, 0.3] call _fnc_rgba, [_ox - _sideW / 4, _oy - _sideH / 4, _sideW / 2, _sideH / 2]] call _fnc_setPicture;
    [
        _controls get "radarRangeLabel",
        format ["<t size='%1' font='PuristaMedium' color='%2'>%3M</t>", _s * 0.6, _headerHex, round _range],
        _scopeX + pixelW * 3, _scopeTop + pixelH * 2, _sideW / 2
    ] call _fnc_setText;

    // Where the frame draws blips: centre, metres to screen (range sits on the dial's outer ring, 90% out), half size
    private _ringW = 0.9 * _sideW / 2;
    private _ringH = 0.9 * _sideH / 2;
    _frame set ["radar", [_ox, _oy, _ringW / _range, _ringH / _range, _ringW, _ringH, _range, _s]];

    // Squad list: you and your leader first, then squad order
    private _listX = _scopeX + _sideW + _pad;
    private _lines = [];
    private _ordered = [_squad select {(_x select 0) == _leader}, _squad select {(_x select 0) != _leader}];
    _ordered = (_ordered select 0) + (_ordered select 1);
    {
        _x params ["_member", "_color", "_isDown"];
        private _name = toUpper name _member;
        if (count _name > 16) then {_name = (_name select [0, 14]) + ".."};
        private _tags = "";
        if (_member == _leader) then {_tags = _tags + " SL"};
        if ((_member getVariable ["ace_medical_medicClass", parseNumber (_member getUnitTrait "medic")]) > 0) then {_tags = _tags + " MED"};
        private _right = switch (true) do {
            case (_isDown): {format ["<t color='%1' font='PuristaBold'>DOWN</t>", _warningHex]};
            case (_member == _unit): {format ["<t color='%1'>YOU</t>", _headerHex]};
            default {format ["<t color='%1'>%2M</t>", _headerHex, round (_unit distance _member)]};
        };
        _lines pushBack format [
            "<t size='%1' font='%2' color='%3'>%4</t><t size='%5' color='%6'>%7</t><t size='%5' align='right'>%8</t>",
            _s * 0.8, ["RobotoCondensed", "RobotoCondensedBold"] select (_member == _unit),
            [_color call _fnc_hex, _warningHex] select _isDown, _name call _fnc_escape,
            _s * 0.6, _headerHex, _tags, _right
        ];
    } forEach (_ordered select [0, 10]);
    if (count _ordered > 10) then {
        _lines pushBack format ["<t size='%1' color='%2'>+%3 MORE</t>", _s * 0.6, _headerHex, count _ordered - 10];
    };
    private _listH = [_controls get "radarList", _lines joinString "<br/>", _listX, _scopeTop, _listW] call _fnc_setText;

    private _footerTop = _scopeTop + (_sideH max _listH) + _gap;
    private _footerH = ["radar", _innerX, _footerTop, _w - _stripW - 2 * _pad, "SQUAD NET"] call _fnc_footer;
    private _h = (_footerTop - _posY) + _footerH + _pad;
    ["radar", _posX, _posY, _w, _h] call _fnc_frame;
    (_controls get "radarYou") ctrlShow true;
} else {
    "radar" call _fnc_hide;
};

_radarPos
