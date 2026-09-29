class CfgPatches {
    class solar_60th_weapons_Imploder {
        units[] = {};
        weapons[] = {};
        magazines[] = {"solar_60th_Thermal_Imploder"};
        requiredVersion = 2.0;
        requiredAddons[] = {"IDA_Ammo"};
    };
};

class CfgAmmo {
    // IDA
    class IDA_grenade_Imploder_ammo;

    class solar_60th_Thermal_Imploder_Ammo: IDA_grenade_Imploder_ammo {
        explosionTime = 6;          // IDA default 15
        timeToLive = 7;             // must stay above explosionTime
        soundFly[] = {"", 0, 1, 1}; // remove IDA's countdown music (Imploder_Timer.ogg)
    };
};

class CfgMagazines {
    // IDA
    class IDA_grenade_Imploder_mag;

    class solar_60th_Thermal_Imploder: IDA_grenade_Imploder_mag {
        author = "Caleb";
        ammo = "solar_60th_Thermal_Imploder_Ammo";
        displayName = "[60th] Thermal Imploder";
        displayNameShort = "Thermal Imploder";
        descriptionShort = "Anti-armour thermal imploder. Long fuse, massive blast.";
    };
};

class CfgWeapons {
    class GrenadeLauncher;
    class Throw: GrenadeLauncher {
        muzzles[] += {"solar_60th_Thermal_Imploder_Muzzle"};
        class ThrowMuzzle;
        class solar_60th_Thermal_Imploder_Muzzle: ThrowMuzzle {
            magazines[] = {"solar_60th_Thermal_Imploder"};
        };
    };
};
