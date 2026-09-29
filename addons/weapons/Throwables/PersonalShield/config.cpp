class CfgPatches {
    class solar_60th_weapons_Shield {
        units[] = {};
        weapons[] = {};
        magazines[] = {"solar_60th_Personal_Shield"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Equipment"};
    };
};

class CfgMagazines {
    // 3AS
    class ShieldGrenade_Mag;

    class solar_60th_Personal_Shield: ShieldGrenade_Mag {
        author = "Caleb";
        displayName = "[60th] Personal Shield";
        displayNameShort = "Personal Shield";
        descriptionShort = "Deployable energy shield that protects against incoming fire.";
    };
};

class CfgWeapons {
    class GrenadeLauncher;
    class Throw: GrenadeLauncher {
        muzzles[] += {"solar_60th_Personal_Shield_Muzzle"};
        // 3AS: carries the Fired event handler for the shield, which is required for it to work
        class ShieldMuzzle;
        class solar_60th_Personal_Shield_Muzzle: ShieldMuzzle {
            magazines[] = {"solar_60th_Personal_Shield"};
        };
    };
};
