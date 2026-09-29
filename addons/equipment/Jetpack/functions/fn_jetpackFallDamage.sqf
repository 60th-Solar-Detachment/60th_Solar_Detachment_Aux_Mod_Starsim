/*
 * Turns ACE damage off just before a unit wearing a jumppack hits the ground, and back on half a second after landing.
 * Only the last moment of the fall is covered, so you can still be shot while flying. Called every frame.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 */
params ["_unit"];

private _protected = missionNamespace getVariable ["solar_60th_jetpack_protected", objNull];

// Already protecting someone: give damage back once they've landed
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
if (getNumber (configFile >> "CfgVehicles" >> backpack _unit >> "jen_jetpacks_core_isJetpack") != 1) exitWith {};

// Leave it alone if Zeus or the mission already made them invincible
if !(_unit getVariable ["ace_medical_allowDamage", true]) exitWith {};

// About to land: within 3 m, or within half a second at the current fall speed
private _fallSpeed = -(velocity _unit select 2);
if (_fallSpeed > 2 && {(getPos _unit select 2) < (3 max (_fallSpeed * 0.5))}) then {
    _unit setVariable ["ace_medical_allowDamage", false];
    solar_60th_jetpack_protected = _unit;
    solar_60th_jetpack_startedAt = time;
    solar_60th_jetpack_landedAt = -1;
};
