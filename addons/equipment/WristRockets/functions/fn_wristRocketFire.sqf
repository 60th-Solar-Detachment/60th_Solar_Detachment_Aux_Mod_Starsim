/*
 * Fires the loaded wrist rocket where the unit is looking.
 * Uses the 3AS B2 wrist rocket and the quiet grenade launcher thump the B2 launcher uses.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Fired <BOOL>
 */
params ["_unit"];

if !(_unit getVariable ["solar_60th_wristRocket_loaded", false]) exitWith {
    ["Wrist rocket not loaded"] call ace_common_fnc_displayTextStructured;
    false
};

_unit setVariable ["solar_60th_wristRocket_loaded", false];

// Point the arm out
if (!ace_common_isReloading && {!isSwitchingWeapon _unit} && {stance _unit != "PRONE"}) then {
    [_unit, "GesturePoint", 1] call ace_common_fnc_doGesture;
};

// Give the unit a little time to point their arm out before firing the rocket
[{
    params ["_unit"];

    // Dont fire if the unit is dead or unconscious
    if (!alive _unit) exitWith {};

    // Spawn just in front of the unit's face so it doesn't collide with the unit
    private _dir = getCameraViewDirection _unit;
    private _pos = (eyePos _unit) vectorAdd (_dir vectorMultiply 1.5);

    private _rocket = createVehicle ["3AS_R_DWRockets_AT", [0, 0, 0], [], 0, "CAN_COLLIDE"];
    _rocket setPosASL _pos;
    _rocket setVectorDir _dir;
    _rocket setVelocity (_dir vectorMultiply 100);

    // Credit kills and damage to the shooter (setShotParents only works on the server)
    [_rocket, [_unit, _unit]] remoteExecCall ["setShotParents", 2];

    // Firing drops LS active camo (does nothing if it isn't on)
    if (!isNil "ls_activecamo_fnc_deactivate") then {
        _unit call ls_activecamo_fnc_deactivate;
    };

    // Launch sound, heard by everone in 150m radius
    private _sound = selectRandom [
        "3AS_Weapons\B2_Rocket_Launcher\sound\B2_Rocket_Launcher_Thump_01.ogg",
        "3AS_Weapons\B2_Rocket_Launcher\sound\B2_Rocket_Launcher_Thump_02.ogg",
        "3AS_Weapons\B2_Rocket_Launcher\sound\B2_Rocket_Launcher_Thump_03.ogg"
    ];
    playSound3D [_sound, _unit, false, eyePos _unit, 2, 1, 150
    ];
}, [_unit], 0.35] call CBA_fnc_waitAndExecute;

true

