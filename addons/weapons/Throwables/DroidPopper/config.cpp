class CfgPatches {
    class solar_60th_weapons_DroidPopper {
        units[] = {};
        weapons[] = {};
        magazines[] = {"solar_60th_DroidPopper"};
        requiredVersion = 2.10; // setDamage with a killer
        requiredAddons[] = {"cba_xeh", "JLTS_weapons_Grenades"};
    };
};

// Droid popper: JLTS EMP grenade that also destroys every B1 battle droid within killRadius when it goes off.
// B1 classes are matched by parent (isKindOf). JLTS builds each B1 role on its own vanilla class rather than on
// the E-5 B1, so every role is listed; their Geonosis/Scum/Training variants inherit from these. Legion Studios'
// B1s share ls_droid_b1, and WebKnight's 3AS and LS B1s share their two baseclasses.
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
