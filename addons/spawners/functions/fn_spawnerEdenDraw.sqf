/*
 * Eden only, every frame. Draws pad rings (blue air, green ground, red overlapping), facing arrow and a label.
 * Pad list refreshes twice a second
 */
if (!is3DEN) exitWith {};

if (diag_tickTime >= solar_60th_spawner_edenNext) then {
    solar_60th_spawner_edenNext = diag_tickTime + 0.5;

    private _pads = ((all3DENEntities select 0) select {_x isKindOf "solar_60th_spawner_pad_base"}) apply {
        private _type = getText (configOf _x >> "solar_60th_spawner_type");
        private _radius = (_x get3DENAttribute "solar_60th_spawner_radius") param [0, getNumber (configOf _x >> "solar_60th_spawner_radius")];
        if (_radius isEqualType "") then {_radius = parseNumber _radius};
        private _vehicles = [_type] call solar_60th_fnc_spawnerVehicles;
        private _fits = {([_x select 2] call solar_60th_fnc_spawnerVehicleRadius) <= _radius} count _vehicles;
        [_x, _type, _radius, format ["%1 PAD  %2 m  fits %3/%4", toUpper _type, _radius, _fits, count _vehicles], false]
    };
    {
        _x params ["_pad", "", "_radius"];
        if ((_pads findIf {(_x select 0) != _pad && {(_pad distance2D (_x select 0)) < (_radius + (_x select 2))}}) != -1) then {
            _x set [4, true];
        };
    } forEach _pads;
    solar_60th_spawner_edenPads = _pads;
};

private _camera = get3DENCamera;
{
    _x params ["_pad", "_type", "_radius", "_label", "_overlap"];
    if (isNull _pad || {(_camera distance _pad) > 1500}) then {continue};

    private _color = switch (true) do {
        case _overlap: {[0.9, 0.3, 0.3, 1]};
        case (_type == "Air"): {[0.35, 0.6, 0.95, 1]};
        default {[0.35, 0.8, 0.35, 1]};
    };
    // follow terrain on the ground, stay level on decks/roofs
    private _center = ASLToAGL getPosASL _pad;
    private _onGround = (_center select 2) < 0.5;
    private _fnc_point = {
        params ["_distance", "_angle"];
        private _point = _center getPos [_distance, _angle];
        _point set [2, [(_center select 2) + 0.1, 0.1] select _onGround];
        _point
    };

    private _last = [_radius, 0] call _fnc_point;
    for "_angle" from 10 to 360 step 10 do {
        private _next = [_radius, _angle] call _fnc_point;
        drawLine3D [_last, _next, _color];
        _last = _next;
    };

    // Facing arrow
    private _dir = getDir _pad;
    private _tip = [_radius * 0.8, _dir] call _fnc_point;
    drawLine3D [[0, 0] call _fnc_point, _tip, _color];
    drawLine3D [_tip, [_radius * 0.6, _dir - 12] call _fnc_point, _color];
    drawLine3D [_tip, [_radius * 0.6, _dir + 12] call _fnc_point, _color];

    drawIcon3D ["", _color, _center vectorAdd [0, 0, 1.5], 0, 0, 0, _label, 2, 0.035, "PuristaMedium", "center"];
} forEach solar_60th_spawner_edenPads;
