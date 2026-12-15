/*
 * Vehicles a terminal can spawn. All scope 2 solar_60th_faction air or land vehicles (no statics),
 * sorted by subcategory then name. Cached.
 *
 * Arguments:
 * 0: Kind, "Air" or "Ground" <STRING>
 *
 * Return Value:
 * [subcategory name, display name, class name] <ARRAY of ARRAYs>
 */
params ["_type"];

if (isNil "solar_60th_spawner_cache") then {solar_60th_spawner_cache = createHashMap};
if (_type in solar_60th_spawner_cache) exitWith {solar_60th_spawner_cache get _type};

private _kind = ["LandVehicle", "Air"] select (_type == "Air");
private _vehicles = (
    "getText (_x >> 'faction') == 'solar_60th_faction' && {getNumber (_x >> 'scope') == 2}" configClasses (configFile >> "CfgVehicles")
) select {
    private _class = configName _x;
    _class isKindOf _kind && {!(_class isKindOf "StaticWeapon")}
} apply {
    private _subcategory = getText (configFile >> "CfgEditorSubcategories" >> getText (_x >> "editorSubcategory") >> "displayName");
    if (_subcategory == "") then {_subcategory = "Other"};
    [_subcategory, getText (_x >> "displayName"), configName _x]
};
_vehicles sort true;

solar_60th_spawner_cache set [_type, _vehicles];
_vehicles
