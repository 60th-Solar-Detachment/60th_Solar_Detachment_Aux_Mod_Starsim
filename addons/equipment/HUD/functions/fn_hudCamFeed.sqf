/*
 * The Camera panel ([HLM-CAM]): the watched squad member's name, distance and helmet cam feed, or why there isn't
 * one. Also uses _camTarget, who's being watched.
 *
 * Runs inside fn_hudUpdate (call) and uses the locals it sets up: _unit, _controls, the colours, sizes, _frame,
 * _squad and the _fnc_ panel helpers.
 */
// Set by fn_hudUpdate
#pragma hemtt ignore_variables ["_aspect", "_camTarget", "_controls", "_gap", "_headerHex", "_pad", "_pulse", "_s", "_stripW", "_tabH", "_tabW", "_textHex", "_unit", "_warningHex", "_fnc_escape", "_fnc_footer", "_fnc_frame", "_fnc_hide", "_fnc_rgba", "_fnc_setBox", "_fnc_setText", "_fnc_tab"]
// Camera feed, bottom right by default. Position and width from the layout editor
if (!isNull _camTarget) then {
    ("solar_60th_hud_cam_grid" call solar_60th_fnc_hudLayout) params ["_camX", "_camY", "_camW"];
    // Keep the whole panel on screen. Its height depends on the width and the text, so last frame's height is used
    _camW = _camW min safeZoneW;
    _camX = (_camX min (safeZoneX + safeZoneW - _camW)) max safeZoneX;
    _camY = (_camY min (safeZoneY + safeZoneH - (missionNamespace getVariable ["solar_60th_hud_camH", 0]))) max safeZoneY;
    private _innerX = _camX + _stripW + _pad;
    private _innerW = _camW - _stripW - 2 * _pad;
    private _feedH = (_innerW / 2) * _aspect; // the feed renders at 2:1
    private _status = solar_60th_hud_camStatus;

    private _titleText = format [
        "<t size='%1' font='PuristaSemibold' color='%2'>%3</t><t size='%4' align='right' font='PuristaMedium' color='%5'>%6</t>",
        _s * 0.8, _textHex, toUpper ((name _camTarget) call _fnc_escape), _s * 0.7, _headerHex,
        [format ["%1M", round (_unit distance _camTarget)], "OFFLINE"] select (_status != "")
    ];
    // Header: HLM-CAM tab, the live dot, then their name and distance, with the feed underneath
    private _dotH = 0.008 * _s;
    private _dotW = _dotH / _aspect;
    private _titleX = _innerX + _tabW + _gap + _dotW + _gap;
    private _titleW = _innerW - (_titleX - _innerX);
    private _titleCtrl = _controls get "camTitle";
    private _titleH = [_titleCtrl, _titleText, _titleX, 0, _titleW] call _fnc_setText;
    private _rowH = _titleH max _tabH;
    private _h = _pad + _rowH + _gap + _feedH + _pad;
    private _top = _camY;

    ["cam", _innerX, _top + _pad, "HLM-CAM"] call _fnc_tab;
    _titleCtrl ctrlSetPosition [_titleX, _top + _pad + (_rowH - _titleH) / 2, _titleW, _titleH];
    _titleCtrl ctrlCommit 0;
    [_controls get "camDot", [[1, 0.2, 0.2], [0.25, 1] select (_pulse && {_status == ""})] call _fnc_rgba, [_innerX + _tabW + _gap, _top + _pad + (_rowH - _dotH) / 2, _dotW, _dotH]] call _fnc_setBox;

    private _feedY = _top + _pad + _rowH + _gap;
    private _feed = _controls get "camFeed";
    _feed ctrlSetPosition [_innerX, _feedY, _innerW, _feedH];
    _feed ctrlCommit 0;
    _feed ctrlShow (_status == "");

    private _statusCtrl = _controls get "camStatus";
    if (_status == "") then {
        _statusCtrl ctrlShow false;
    } else {
        _statusCtrl ctrlSetStructuredText parseText format [
            "<t size='%1' align='center' font='PuristaBold' color='%2'>%3</t>", _s * 0.9, _warningHex, _status
        ];
        _statusCtrl ctrlSetPosition [_innerX, _feedY + _feedH / 2 - 0.025 * _s, _innerW, 0.05 * _s];
        _statusCtrl ctrlCommit 0;
        _statusCtrl ctrlShow true;
    };

    private _footerH = ["cam", _innerX, _feedY + _feedH + _gap, _innerW, "HELMET CAM"] call _fnc_footer;
    _h = _h + _footerH + _gap;
    ["cam", _camX, _top, _camW, _h] call _fnc_frame;
    solar_60th_hud_camH = _h;
} else {
    "cam" call _fnc_hide;
};
