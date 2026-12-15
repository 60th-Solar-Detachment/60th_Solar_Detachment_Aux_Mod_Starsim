/*
 * Room a vehicle needs on a pad (half the footprint diagonal). Measured once on a local copy and cached.
 *
 * Arguments:
 * 0: Vehicle class <STRING>
 *
 * Return Value:
 * Radius, metres <NUMBER>
 */
params ["_class"];

if (isNil "solar_60th_spawner_radii") then {solar_60th_spawner_radii = createHashMap};
private _known = solar_60th_spawner_radii get _class;
if (!isNil "_known") exitWith {_known};

private _vehicle = _class createVehicleLocal [0, 0, 0];
(boundingBoxReal _vehicle) params ["_min", "_max"];
deleteVehicle _vehicle;
private _radius = (vectorMagnitude [(_max select 0) - (_min select 0), (_max select 1) - (_min select 1), 0]) / 2;

solar_60th_spawner_radii set [_class, _radius];
_radius
