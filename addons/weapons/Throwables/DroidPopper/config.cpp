class CfgPatches {
    class solar_60th_weapons_DroidPopper {
        units[] = {};
        weapons[] = {};
        magazines[] = {"solar_60th_DroidPopper"};
        requiredVersion = 2.10; // setDamage with a killer
        requiredAddons[] = {"cba_xeh", "JLTS_weapons_Grenades"};
    };
};

// Droid popper. JLTS EMP nade that also kills every B1 in killRadius.
// matched with isKindOf. JLTS B1 roles don't share a parent so they're all listed, LS and WebKnight B1s do
class solar_60th_DroidPopper_Settings {
    killRadius = 15;
    targets[] = {
        "JLTS_Droid_B1_E5", "JLTS_Droid_B1_AR", "JLTS_Droid_B1_AT", "JLTS_Droid_B1_Commander",
        "JLTS_Droid_B1_Marine", "JLTS_Droid_B1_Crew", "JLTS_Droid_B1_Pilot", "JLTS_Droid_B1_Sniper",
        "ls_droid_b1",
        "WBK_3AS_B1_Baseclass", "WBK_LS_B1_Baseclass"
    };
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
