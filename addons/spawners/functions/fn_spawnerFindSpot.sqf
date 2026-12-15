/*
 * Server. Finds where to put a vehicle, in this order:
 *   1. synced pads
 *   2. pads within the search radius (zeus placed)
 *   3. in front of the terminal (only if there are no pads)
 * Skips pads too small for the vehicle. First clear spot wins, wrecks on it get deleted.
 *
 * Arguments:
 * 0: Terminal <OBJECT>
 * 1: Kind, "Air" or "Ground" <STRING>
 * 2: The vehicle's radius, metres <NUMBER>
 * 3: The vehicle being placed, left out of the check <OBJECT>
 *
 * Return Value:
 * [position ASL, direction, vector up] <ARRAY>, or why there's no spot <STRING>
 */
params ["_terminal", "_type", "_radius", "_ignore"];

private _fnc_ofType = {getText (configOf _x >> "solar_60th_spawner_type") == _type};
private _pads = (synchronizedObjects _terminal) select {_x isKindOf "solar_60th_spawner_pad_base" && _fnc_ofType};
if (_pads isEqualTo []) then {
    _pads = (nearestObjects [_terminal, ["solar_60th_spawner_pad_base"], solar_60th_spawner_padRadius]) select _fnc_ofType;
};

// Pads too small for the vehicle are skipped
private _spots = (_pads select {
    (_x getVariable ["solar_60th_spawner_radius", getNumber (configOf _x >> "solar_60th_spawner_radius")]) >= _radius
}) apply {[getPosASL _x, getDir _x, vectorUp _x]};
if (_pads isNotEqualTo [] && {_spots isEqualTo []}) exitWith {
    format ["No pad here is big enough. This vehicle needs a %1 m pad radius.", ceil _radius]
};
if (_pads isEqualTo []) then {
    private _pos = _terminal getPos [_radius + 5, getDir _terminal];
    _spots = [[AGLToASL _pos, getDir _terminal, surfaceNormal _pos]];
};

private _fnc_nearby = {
    params ["_posASL"];
    ((ASLToAGL _posASL) nearObjects ["AllVehicles", _radius + 1]) select {_x != _ignore}
};
private _index = _spots findIf {((_x call _fnc_nearby) findIf {alive _x}) == -1};
if (_index == -1) exitWith {"Every spawn pad is blocked. Clear one and try again."};

private _spot = _spots select _index;
{
    if (!(_x isKindOf "CAManBase")) then {
        deleteVehicleCrew _x;
        deleteVehicle _x;
    };
} forEach (_spot call _fnc_nearby);

_spot
