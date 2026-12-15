/*
 * onLBSelChanged for the vehicle list. Fills in preview, name and stats.
 *
 * Arguments:
 * 0: Vehicle list <CONTROL>
 * 1: Row picked <NUMBER>
 */
params ["_list", "_index"];

private _display = ctrlParent _list;
private _class = if (_index < 0) then {""} else {_list lbData _index};
solar_60th_spawner_selected = _class;

private _preview = _display displayCtrl 301;
private _name = _display displayCtrl 302;
private _info = _display displayCtrl 303;
(_display displayCtrl 400) ctrlEnable (_class != "");
if (_class == "") exitWith {
    _preview ctrlSetText "";
    _name ctrlSetStructuredText parseText "";
    _info ctrlSetStructuredText parseText "";
};

private _cfg = configFile >> "CfgVehicles" >> _class;
private _accentHex = ((missionNamespace getVariable ["solar_60th_hud_colorAccent", [0.85, 0.52, 0.17, 1]]) select [0, 3]) call solar_60th_fnc_uiHex;

_preview ctrlSetText getText (_cfg >> "editorPreview");
_name ctrlSetStructuredText parseText format [
    "<t font='PuristaBold' color='%2'>%1</t>", (getText (_cfg >> "displayName")) call solar_60th_fnc_uiEscape, _accentHex
];

// all weapons incl. turrets, no dupes
private _fnc_turretWeapons = {
    params ["_turretsOf"];
    private _found = [];
    {
        _found append getArray (_x >> "weapons");
        _found append ([_x] call _fnc_turretWeapons);
    } forEach ("true" configClasses (_turretsOf >> "Turrets"));
    _found
};
private _weapons = (getArray (_cfg >> "weapons")) + ([_cfg] call _fnc_turretWeapons);
_weapons = ((_weapons apply {getText (configFile >> "CfgWeapons" >> _x >> "displayName")}) select {_x != ""}) arrayIntersect [];

private _crew = [_class, false] call BIS_fnc_crewCount;
private _passengers = ([_class, true] call BIS_fnc_crewCount) - _crew;
private _subcategory = getText (configFile >> "CfgEditorSubcategories" >> getText (_cfg >> "editorSubcategory") >> "displayName");

private _rows = [
    ["CATEGORY", _subcategory],
    ["CREW", str _crew],
    ["PASSENGERS", str _passengers],
    ["TOP SPEED", format ["%1 km/h", round getNumber (_cfg >> "maxSpeed")]],
    ["FOOTPRINT", format ["needs a %1 m pad radius", ceil ([_class] call solar_60th_fnc_spawnerVehicleRadius)]],
    ["ARMAMENT", ["None", _weapons joinString ", "] select (_weapons isNotEqualTo [])]
];
_info ctrlSetStructuredText parseText (
    (_rows apply {
        format ["<t color='%3' font='PuristaBold'>%1</t>  %2", _x select 0, (_x select 1) call solar_60th_fnc_uiEscape, _accentHex]
    }) joinString "<br/>"
);
