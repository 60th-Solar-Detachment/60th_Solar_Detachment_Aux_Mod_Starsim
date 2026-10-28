/*
 * Fires the loaded wrist launcher round where the unit is looking, with a grenade launcher thump.
 * The round's item config says what flies (solar_60th_wristRocket_projectile, at solar_60th_wristRocket_speed) and
 * what runs once it's out (solar_60th_wristRocket_onFired, e.g. the grapple hook tracking where it lands).
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Fired <BOOL>
 */
params ["_unit"];

if !(_unit getVariable ["solar_60th_wristRocket_loaded", false]) exitWith {
    ["Wrist launcher not loaded"] call ace_common_fnc_displayTextStructured;
    false
};

_unit setVariable ["solar_60th_wristRocket_loaded", false];

// Point the arm out
if (!ace_common_isReloading && {!isSwitchingWeapon _unit} && {stance _unit != "PRONE"}) then {
    [_unit, "GesturePoint", 1] call ace_common_fnc_doGesture;
};

// Give the unit a little time to point their arm out before firing
[{
    params ["_unit"];

    // Dont fire if the unit is dead or unconscious. Knocked out mid-draw, the round stays loaded
    if (!alive _unit) exitWith {};
    if (_unit getVariable ["ACE_isUnconscious", false]) exitWith {
        _unit setVariable ["solar_60th_wristRocket_loaded", true];
    };

    private _round = configFile >> "CfgWeapons" >> (_unit getVariable ["solar_60th_wristRocket_round", "solar_60th_WristRocket_Ammo"]);

    // Spawn just in front of the unit's face so it doesn't collide with the unit
    private _dir = getCameraViewDirection _unit;
    private _pos = (eyePos _unit) vectorAdd (_dir vectorMultiply 1.5);

    // Full orientation, not just a direction: aimed steeply up or down, setVectorDir alone leaves the up vector
    // undefined and the rocket flies twisted. Up is world up, or north when aiming straight up or down
    private _worldUp = [[0, 0, 1], [0, 1, 0]] select (abs (_dir select 2) > 0.99);
    private _side = _dir vectorCrossProduct _worldUp;
    private _up = vectorNormalized (_side vectorCrossProduct _dir);

    private _projectile = createVehicle [getText (_round >> "solar_60th_wristRocket_projectile"), [0, 0, 0], [], 0, "CAN_COLLIDE"];
    _projectile setPosASL _pos;
    _projectile setVectorDirAndUp [_dir, _up];
    _projectile setVelocity (_dir vectorMultiply getNumber (_round >> "solar_60th_wristRocket_speed"));

    // Credit kills and damage to the shooter (setShotParents only works on the server)
    [_projectile, [_unit, _unit]] remoteExecCall ["setShotParents", 2];

    private _onFired = getText (_round >> "solar_60th_wristRocket_onFired");
    if (_onFired != "") then {
        [_unit, _projectile] call (missionNamespace getVariable [_onFired, {}]);
    };

    // Launch sound, heard by everyone in 150m radius. The vanilla UGL thump, same as 3AS's own wrist launcher
    playSound3D ["A3\Sounds_F\weapons\Grenades\ugl_shot_1.wss", _unit, false, eyePos _unit, 2, 1, 150];
}, [_unit], 0.35] call CBA_fnc_waitAndExecute;

true
