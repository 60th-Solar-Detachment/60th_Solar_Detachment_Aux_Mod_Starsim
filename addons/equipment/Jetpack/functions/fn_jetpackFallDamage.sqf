/*
 * Turns ACE damage off right before landing and back on 0.5s after. Only the end of the fall, so you can still get
 * shot while flying. Every frame.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 */
params ["_unit"];

private _protected = missionNamespace getVariable ["solar_60th_jetpack_protected", objNull];

// landed, turn damage back on
if (!isNull _protected) exitWith {
    if (isTouchingGround _protected && {abs (velocity _protected select 2) < 1} && {solar_60th_jetpack_landedAt < 0}) then {
        solar_60th_jetpack_landedAt = time;
    };

    if (
        _protected != _unit // switched unit (Zeus remote control, respawn)
        || {!alive _protected}
        || {solar_60th_jetpack_landedAt >= 0 && {time > solar_60th_jetpack_landedAt + 0.5}}
        || {time > solar_60th_jetpack_startedAt + 5} // stuck mid-air, don't leave them invincible
    ) then {
        _protected setVariable ["ace_medical_allowDamage", true];
        solar_60th_jetpack_protected = objNull;
    };
};

if (!alive _unit || {!isNull objectParent _unit} || {isTouchingGround _unit}) exitWith {};
if (getNumber (configFile >> "CfgVehicles" >> backpack _unit >> "CJETPACK_isJetpack") != 1) exitWith {};

// don't touch it if zeus/mission already made them invincible
if !(_unit getVariable ["ace_medical_allowDamage", true]) exitWith {};

// within 3m or 0.5s of the ground
private _fallSpeed = -(velocity _unit select 2);
if (_fallSpeed > 2 && {(getPos _unit select 2) < (3 max (_fallSpeed * 0.5))}) then {
    _unit setVariable ["ace_medical_allowDamage", false];
    solar_60th_jetpack_protected = _unit;
    solar_60th_jetpack_startedAt = time;
    solar_60th_jetpack_landedAt = -1;
};
