class CfgPatches {
    class solar_60th_equipment_ActiveCamo {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"cba_main", "ls_activecamo"};
    };
};

// Firing a weapon drops LS active camo straight away, whatever LS's "Allow Firing" setting is.
// Grenades (Throw) and placed explosives (Put) don't count as shooting, nor does LS stealth ammo.
// The wrist rocket is spawned by script rather than fired, so fn_wristRocketFire drops it separately.
class Extended_FiredBIS_EventHandlers {
    class CAManBase {
        class solar_60th_activeCamo {
            firedBIS = "params ['_unit', '_weapon', '', '', '', '', '_projectile']; if (local _unit && {_unit getVariable ['ls_activecamo_active', false]} && {!(_weapon in ['Throw', 'Put'])} && {getNumber (configOf _projectile >> 'ls_activecamo_isStealthAmmo') != 1}) then {_unit call ls_activecamo_fnc_deactivate};";
        };
    };
};
