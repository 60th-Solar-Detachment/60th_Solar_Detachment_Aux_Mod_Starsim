/*
 * Refreshes the Squad Lead Panel. Called twice a second while it's open (fn_slPanelOpen), and straight away when a
 * section is picked or the airborne condition is set.
 *
 * Squad Status:    every squad member, leader first (Med Scanner squad list, so KIA members stay on),
 *                  SL / MED tags, and a light for ammo, launcher and medical (solar_60th_fnc_slPanelMember)
 * Airborne Status: the four conditions, the one in effect lit, and who set it when
 */
private _display = uiNamespace getVariable ["solar_60th_slPanel_display", displayNull];
if (isNull _display) exitWith {};

private _unit = call CBA_fnc_currentUnit;
if (!alive _unit || {!([_unit] call solar_60th_fnc_slPanelCanUse)}) exitWith {_display closeDisplay 2};

private _fnc_hex = {(_this select [0, 3]) call BIS_fnc_colorRGBtoHTML};
private _fnc_rgba = {params ["_color", "_alpha"]; (_color select [0, 3]) + [_alpha]};
private _fnc_escape = {
    ((_this regexReplace ["&", "&amp;"]) regexReplace ["<", "&lt;"]) regexReplace [">", "&gt;"]
};
private _accent = solar_60th_hud_colorAccent;
private _headerHex = solar_60th_hud_colorHeader call _fnc_hex;
private _textHex = solar_60th_hud_colorText call _fnc_hex;
private _section = solar_60th_slPanel_section;

// Status light: status colour with a glow. Black's own colour doesn't show on the dark panel, so it's charcoal with a
// white outline, same as the HUD's Notifications meter. -1 hides it
private _fnc_light = {
    params ["_glow", "_dot", "_status", ["_alpha", 1]];
    if (_status < 0) exitWith {
        _glow ctrlShow false;
        _dot ctrlShow false;
    };
    if (_status >= 3) then {
        _glow ctrlSetBackgroundColor [0.95, 0.95, 0.95, 0.9 * _alpha];
        _dot ctrlSetBackgroundColor [0.17, 0.17, 0.17, 1];
    } else {
        private _color = _status call solar_60th_fnc_hudStatusColor;
        _glow ctrlSetBackgroundColor (_color + [0.3 * _alpha]);
        _dot ctrlSetBackgroundColor (_color + [_alpha]);
    };
    _glow ctrlShow true;
    _dot ctrlShow true;
};

// Sections: the picked one is lit
{
    (_display displayCtrl _x) ctrlSetBackgroundColor ([_accent, [0.2, 0.7] select (_forEachIndex == _section)] call _fnc_rgba);
} forEach [201, 202];
(_display displayCtrl 300) ctrlSetText (["SQD-STS", "AB-COND"] select _section);

// Title
private _group = group _unit;
private _members = [_unit] call solar_60th_fnc_medScannerSquad; // [[name, unit], ...], leader first
(_display displayCtrl 100) ctrlSetStructuredText parseText format [
    "<t size='1.3' font='PuristaBold' color='%1'>SQUAD LEAD</t><t size='1.3' font='PuristaLight' color='%1'>  //  %2</t>",
    _headerHex, ["SQUAD STATUS", "AIRBORNE STATUS"] select _section
];
private _time = date;
(_display displayCtrl 101) ctrlSetStructuredText parseText format [
    "<t align='right' size='1.05' font='PuristaBold' color='%1'>%2 MEMBERS</t><t align='right' size='1.05' color='%3'>     %4  //  %5:%6</t>",
    _accent call _fnc_hex, count _members, _headerHex, toUpper ((groupId _group) call _fnc_escape),
    [_time select 3, 2] call CBA_fnc_formatNumber, [_time select 4, 2] call CBA_fnc_formatNumber
];

// Squad Status
private _rows = _display getVariable ["solar_60th_slPanel_rows", []];
{(_display displayCtrl _x) ctrlShow (_section == 0)} forEach [310, 311, 312, 313, 314];
if (_section == 0) then {
    private _more = ["", format ["  //  +%1 MORE", count _members - count _rows]] select (count _members > count _rows);
    {
        _x params ["_idc", "_label"];
        (_display displayCtrl _idc) ctrlSetStructuredText parseText format [
            "<t size='0.75' font='PuristaBold' color='%1'>%2</t>", _headerHex, _label
        ];
    } forEach [[310, "MEMBER" + _more], [311, "AMMO"], [312, "LAUNCHER"], [313, "MEDICAL"]];

    private _leader = leader _group;
    {
        _x params ["_stripe", "_nameCtrl", "_cells"];
        private _entry = _members param [_forEachIndex, []];
        if (_entry isEqualTo []) then {
            {_x ctrlShow false} forEach [_stripe, _nameCtrl];
            {{_x ctrlShow false} forEach _x} forEach _cells;
        } else {
            _entry params ["_name", "_member"];
            _name = toUpper _name;
            if (count _name > 18) then {_name = (_name select [0, 16]) + ".."};
            private _tags = "";
            if (_member == _leader) then {_tags = _tags + "  SL"};
            if ((_member getVariable ["ace_medical_medicClass", parseNumber (_member getUnitTrait "medic")]) > 0) then {_tags = _tags + "  MED"};
            _nameCtrl ctrlSetStructuredText parseText format [
                "<t size='0.85' font='%1' color='%2'>%3</t><t size='0.65' font='PuristaBold' color='%4'>%5</t>",
                ["PuristaSemibold", "PuristaBold"] select (_member == _unit), [_textHex, "#777777"] select (!alive _member),
                _name call _fnc_escape, _accent call _fnc_hex, _tags
            ];
            {_x ctrlShow true} forEach [_stripe, _nameCtrl];

            {
                _x params ["_status", "_text"];
                (_cells select _forEachIndex) params ["_glow", "_dot", "_textCtrl"];
                [_glow, _dot, _status] call _fnc_light;
                _textCtrl ctrlSetStructuredText parseText format [
                    "<t size='0.75' font='PuristaMedium' color='%1'>%2</t>", _headerHex, _text
                ];
                _textCtrl ctrlShow true;
            } forEach ([_member] call solar_60th_fnc_slPanelMember);
        };
    } forEach _rows;
} else {
    {
        _x params ["_stripe", "_nameCtrl", "_cells"];
        {_x ctrlShow false} forEach [_stripe, _nameCtrl];
        {{_x ctrlShow false} forEach _x} forEach _cells;
    } forEach _rows;
};

// Airborne Status
private _lights = _display getVariable ["solar_60th_slPanel_lights", []];
{(_display displayCtrl _x) ctrlShow (_section == 1)} forEach [400, 401, 402, 403, 430, 431, 432, 433, 440];
if (_section == 1) then {
    (missionNamespace getVariable ["solar_60th_airborne_condition", [0, "", ""]]) params [["_current", 0], ["_by", ""], ["_at", ""]];
    private _names = ["GREEN", "YELLOW", "RED", "BLACK"];
    {
        private _active = _forEachIndex == _current;
        (_display displayCtrl (400 + _forEachIndex)) ctrlSetBackgroundColor ([_accent, [0.2, 0.7] select _active] call _fnc_rgba);
        (_display displayCtrl (430 + _forEachIndex)) ctrlSetStructuredText parseText format [
            "<t size='0.85' font='%1' color='%2'>%3</t>", ["PuristaMedium", "PuristaBold"] select _active, [_headerHex, _textHex] select _active, _x
        ];
        (_lights select _forEachIndex) params ["_glow", "_dot"];
        [_glow, _dot, _forEachIndex, [0.35, 1] select _active] call _fnc_light;
    } forEach [
        "FULL FREE WILL JETPACK USE",
        "LIMITED USE OF JETPACKS",
        "EMERGENCY USE ONLY",
        "NO JETPACK USE WHATSOEVER"
    ];
    (_display displayCtrl 440) ctrlSetStructuredText parseText format [
        "<t size='0.85' font='PuristaBold' color='%1'>IN EFFECT: CONDITION %2</t><t size='0.75' align='right' color='%3'>%4</t>",
        ((_current call solar_60th_fnc_hudStatusColor) apply {_x max 0.5}) call _fnc_hex, _names select _current, _headerHex,
        ["DEFAULT", format ["SET BY %1  //  %2", toUpper (_by call _fnc_escape), _at]] select (_by != "")
    ];
} else {
    {{_x ctrlShow false} forEach _x} forEach _lights;
};

// Hint
(_display displayCtrl 510) ctrlSetStructuredText parseText format [
    "<t size='0.65' font='PuristaLight' color='%1'>%2</t><t size='0.75' align='right' font='ls_aurebesh' color='%3'>60TH SOLAR</t>",
    _headerHex,
    [
        "AMMO: SPARE MAGS 6+ GREEN / 4-5 YELLOW / 1-3 RED / 0 BLACK   //   LAUNCHER: LOADED + SPARE 3+ GREEN / 2 YELLOW / 1 RED / 0 BLACK",
        "SETS THE AIRBORNE CONDITION FOR EVERYONE   //   SHOWN ON THE HUD OF EVERY AIRBORNE HELMET"
    ] select _section,
    _accent call _fnc_hex
];
