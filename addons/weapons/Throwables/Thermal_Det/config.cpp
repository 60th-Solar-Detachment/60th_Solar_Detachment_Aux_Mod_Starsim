class CfgPatches {
    class solar_60th_weapons_Thermal_Det {
        units[] = {};
        weapons[] = {};
        magazines[] = {"solar_60th_Thermal_Detonator"};
        requiredVersion = 2.0;
        requiredAddons[] = {"IDA_Ammo"};
    };
};

class CfgAmmo {
    // IDA
    class IDA_grenade_Detonator_ammo;

    class solar_60th_Thermal_Detonator_Ammo: IDA_grenade_Detonator_ammo {
        hit = 20;
        indirectHit = 40;
        indirectHitRange = 5;
    };
};

class CfgMagazines {
    // IDA
    class IDA_grenade_Detonator_mag;

    class solar_60th_Thermal_Detonator: IDA_grenade_Detonator_mag {
        author = "Caleb";
        displayName = "[60th] Thermal Detonator";
        displayNameShort = "Thermal Detonator";
        descriptionShort = "Standard-issue thermal detonator.";
        ammo = "solar_60th_Thermal_Detonator_Ammo";
        mass = 8;
    };
};

class CfgWeapons {
    class GrenadeLauncher;
    class Throw: GrenadeLauncher {
        muzzles[] += {"solar_60th_Thermal_Detonator_Muzzle"};
        class ThrowMuzzle;
        class solar_60th_Thermal_Detonator_Muzzle: ThrowMuzzle {
            magazines[] = {"solar_60th_Thermal_Detonator"};
        };
    };
};
