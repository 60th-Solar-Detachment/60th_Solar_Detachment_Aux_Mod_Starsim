class CfgPatches {
    class solar_60th_weapons_DroidPopper {
        units[] = {};
        weapons[] = {};
        magazines[] = {"solar_60th_DroidPopper"};
        requiredVersion = 2.0;
        requiredAddons[] = {"cba_xeh", "JLTS_weapons_Grenades"};
    };
};

// Droid popper: JLTS EMP grenade that also destroys every B1 battle droid within killRadius when it goes off.
// B1 classes are matched by parent (isKindOf), so 3AS (JLTS_Droid_B1_E5) and Legion Studios (ls_droid_b1)
// droids and all their variants are covered. Add more parents to targets[] if needed.
class solar_60th_DroidPopper_Settings {
    killRadius = 15;
    targets[] = {"JLTS_Droid_B1_E5", "ls_droid_b1"};
};

class CfgFunctions {
    class solar_60th {
        class droidPopper {
            file = "\z\solar_60th\addons\weapons\Throwables\DroidPopper\functions";
            class droidPopperFired {};
        };
    };
};

class Extended_FiredBIS_EventHandlers {
    class CAManBase {
        class solar_60th_droidPopper {
            firedBIS = "if (_this select 2 == 'solar_60th_DroidPopper_Muzzle') then {_this call solar_60th_fnc_droidPopperFired};";
        };
    };
};

class CfgAmmo {
    // JLTS
    class JLTS_grenade_emp_ammo;

    class solar_60th_DroidPopper_Ammo: JLTS_grenade_emp_ammo {
        author = "Caleb";
    };
};

class CfgMagazines {
    // JLTS
    class JLTS_grenade_emp_mag;

    class solar_60th_DroidPopper: JLTS_grenade_emp_mag {
        author = "Caleb";
        displayName = "[60th] Droid Popper";
        displayNameShort = "Droid Popper";
        descriptionShort = "EMP grenade. Destroys B1 battle droids caught in the blast.";
        ammo = "solar_60th_DroidPopper_Ammo";
        mass = 8;
    };
};

class CfgWeapons {
    class GrenadeLauncher;
    class Throw: GrenadeLauncher {
        muzzles[] += {"solar_60th_DroidPopper_Muzzle"};
        class ThrowMuzzle;
        class solar_60th_DroidPopper_Muzzle: ThrowMuzzle {
            magazines[] = {"solar_60th_DroidPopper"};
        };
    };
};
