class CfgPatches {
    class solar_60th_weapons_Penetrator {
        units[] = {};
        weapons[] = {};
        magazines[] = {"solar_60th_Thermal_Penetrator"};
        requiredVersion = 2.0;
        requiredAddons[] = {"IDA_Ammo"};
    };
};

class CfgMagazines {
    // IDA
    class IDA_grenade_Penetrator_mag;

    class solar_60th_Thermal_Penetrator: IDA_grenade_Penetrator_mag {
        author = "Caleb";
        displayName = "[60th] Thermal Penetrator";
        displayNameShort = "Thermal Penetrator";
        descriptionShort = "Anti-armour thermal penetrator. Long fuse, massive blast.";
    };
};

class CfgWeapons {
    class GrenadeLauncher;
    class Throw: GrenadeLauncher {
        muzzles[] += {"solar_60th_Thermal_Penetrator_Muzzle"};
        class ThrowMuzzle;
        class solar_60th_Thermal_Penetrator_Muzzle: ThrowMuzzle {
            magazines[] = {"solar_60th_Thermal_Penetrator"};
        };
    };
};
