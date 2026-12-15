/*
 * Fires whatever's loaded where the unit is looking. Projectile/speed/onFired come from the round's config.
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

if (!ace_common_isReloading && {!isSwitchingWeapon _unit} && {stance _unit != "PRONE"}) then {
    [_unit, "GesturePoint", 1] call ace_common_fnc_doGesture;
};

// small delay so the gesture plays first
[{
    params ["_unit"];

    // died or went down mid-gesture. if just knocked out they keep the round
    if (!alive _unit) exitWith {};
    if (_unit getVariable ["ACE_isUnconscious", false]) exitWith {
        _unit setVariable ["solar_60th_wristRocket_loaded", true];
    };

    private _round = configFile >> "CfgWeapons" >> (_unit getVariable ["solar_60th_wristRocket_round", "solar_60th_WristRocket_Ammo"]);

    // 1.5m out so it doesn't hit the shooter
    private _dir = getCameraViewDirection _unit;
    private _pos = (eyePos _unit) vectorAdd (_dir vectorMultiply 1.5);

    // need a proper up vector or it flies sideways when aiming steep up/down
    private _worldUp = [[0, 0, 1], [0, 1, 0]] select (abs (_dir select 2) > 0.99);
    private _side = _dir vectorCrossProduct _worldUp;
    private _up = vectorNormalized (_side vectorCrossProduct _dir);

    private _projectile = createVehicle [getText (_round >> "solar_60th_wristRocket_projectile"), [0, 0, 0], [], 0, "CAN_COLLIDE"];
    _projectile setPosASL _pos;
    _projectile setVectorDirAndUp [_dir, _up];
    _projectile setVelocity (_dir vectorMultiply getNumber (_round >> "solar_60th_wristRocket_speed"));

    // kill credit, server only
    [_projectile, [_unit, _unit]] remoteExecCall ["setShotParents", 2];

    private _onFired = getText (_round >> "solar_60th_wristRocket_onFired");
    if (_onFired != "") then {
        [_unit, _projectile] call (missionNamespace getVariable [_onFired, {}]);
    };

    // vanilla UGL sound, 150m
    playSound3D ["A3\Sounds_F\weapons\Grenades\ugl_shot_1.wss", _unit, false, eyePos _unit, 2, 1, 150];
}, [_unit], 0.35] call CBA_fnc_waitAndExecute;

true
