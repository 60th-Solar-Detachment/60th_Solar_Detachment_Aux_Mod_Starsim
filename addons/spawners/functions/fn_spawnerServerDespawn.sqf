/*
 * Server. Removes the player's last empty vehicle (wrecks count) and frees its slot in the cap.
 *
 * Arguments:
 * 0: Terminal <OBJECT>
 * 1: Player asking <OBJECT>
 */
params ["_terminal", "_player"];

if (isNull _player) exitWith {};
private _fnc_reply = {
    params ["_text", "_ok"];
    ["solar_60th_spawner_result", [_text, _ok], _player] call CBA_fnc_targetEvent;
};

private _uid = getPlayerUID _player;
private _owned = (solar_60th_spawner_owned getOrDefault [_uid, []]) select {!isNull _x};
if (_owned isEqualTo []) exitWith {
    solar_60th_spawner_owned deleteAt _uid;
    ["You have no spawned vehicles.", false] call _fnc_reply;
};

private _index = -1;
for "_i" from (count _owned - 1) to 0 step -1 do {
    if (((crew (_owned select _i)) findIf {alive _x}) == -1) exitWith {_index = _i};
};
if (_index == -1) exitWith {["Your vehicles all have someone in them.", false] call _fnc_reply};

private _vehicle = _owned deleteAt _index;
private _name = getText (configOf _vehicle >> "displayName");
deleteVehicleCrew _vehicle;
deleteVehicle _vehicle;
solar_60th_spawner_owned set [_uid, _owned];

[format ["%1 despawned.", _name], true] call _fnc_reply;
