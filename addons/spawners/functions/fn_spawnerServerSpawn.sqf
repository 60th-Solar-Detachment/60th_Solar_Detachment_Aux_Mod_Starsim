/*
 * Server. Checks distance, cooldown and cap, then spawns on the first clear spot (spawnerFindSpot).
 *
 * Arguments:
 * 0: Terminal <OBJECT>
 * 1: Vehicle class <STRING>
 * 2: Player asking <OBJECT>
 */
params ["_terminal", "_class", "_player"];

if (isNull _terminal || {isNull _player}) exitWith {};
private _fnc_reply = {
    params ["_text", "_ok"];
    ["solar_60th_spawner_result", [_text, _ok], _player] call CBA_fnc_targetEvent;
};

if (!alive _player || {_player distance _terminal > 10}) exitWith {["You're too far from the terminal.", false] call _fnc_reply};

private _type = getText (configOf _terminal >> "solar_60th_spawner_type");
if ((([_type] call solar_60th_fnc_spawnerVehicles) findIf {(_x select 2) == _class}) == -1) exitWith {
    ["This terminal can't spawn that vehicle.", false] call _fnc_reply;
};

private _next = _terminal getVariable ["solar_60th_spawner_next", 0];
if (time < _next) exitWith {
    [format ["Terminal recharging, try again in %1 s.", ceil (_next - time)], false] call _fnc_reply;
};

private _spawned = (_terminal getVariable ["solar_60th_spawner_vehicles", []]) select {alive _x};
_terminal setVariable ["solar_60th_spawner_vehicles", _spawned];
if (solar_60th_spawner_maxVehicles > 0 && {count _spawned >= solar_60th_spawner_maxVehicles}) exitWith {
    [format ["This terminal already has %1 vehicles out. Despawn one first.", count _spawned], false] call _fnc_reply;
};

// spawn it out of the way to measure, then move it
private _vehicle = createVehicle [_class, [0, 0, 0], [], 0, "CAN_COLLIDE"];
_vehicle allowDamage false;
_vehicle enableSimulationGlobal false;
(boundingBoxReal _vehicle) params ["_min", "_max"];
private _radius = (vectorMagnitude [(_max select 0) - (_min select 0), (_max select 1) - (_min select 1), 0]) / 2;

private _spot = [_terminal, _type, _radius, _vehicle] call solar_60th_fnc_spawnerFindSpot;
if (_spot isEqualType "") exitWith {
    deleteVehicle _vehicle;
    [_spot, false] call _fnc_reply;
};
_spot params ["_posASL", "_dir", "_up"];

_vehicle setDir _dir;
_vehicle setPosASL (_posASL vectorAdd [0, 0, 0.2]);
_vehicle setVectorUp _up;
_vehicle enableSimulationGlobal true;
[{_this allowDamage true}, _vehicle, 3] call CBA_fnc_waitAndExecute;

private _uid = getPlayerUID _player;
_vehicle setVariable ["solar_60th_spawner_owner", _uid, true];
_spawned pushBack _vehicle;
_terminal setVariable ["solar_60th_spawner_vehicles", _spawned];
_terminal setVariable ["solar_60th_spawner_next", time + solar_60th_spawner_cooldown];
private _owned = (solar_60th_spawner_owned getOrDefault [_uid, []]) select {!isNull _x};
_owned pushBack _vehicle;
solar_60th_spawner_owned set [_uid, _owned];

// Zeus can see and move it
{_x addCuratorEditableObjects [[_vehicle], true]} forEach allCurators;

[format ["%1 is ready.", getText (configOf _vehicle >> "displayName")], true] call _fnc_reply;
