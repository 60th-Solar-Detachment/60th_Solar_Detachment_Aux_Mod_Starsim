class CfgPatches {
    class solar_60th_weapons_Sonic {
        units[] = {};
        weapons[] = {};
        magazines[] = {"solar_60th_Sonic_Detonator"};
        requiredVersion = 2.0;
        requiredAddons[] = {"IDA_Ammo_Ace"};
    };
};


class CfgMagazines {
    // IDA (ACE)
    class IDA_grenade_Sonic_mag;

    class solar_60th_Sonic_Detonator: IDA_grenade_Sonic_mag {
        author = "Caleb";
        displayName = "[60th] Sonic Detonator";
        displayNameShort = "Sonic Detonator";
        descriptionShort = "Standard-issue sonic detonator.";
    };
};

class CfgWeapons {
    class GrenadeLauncher;
    class Throw: GrenadeLauncher {
        muzzles[] += {"solar_60th_Sonic_Detonator_Muzzle"};
        class ThrowMuzzle;
        class solar_60th_Sonic_Detonator_Muzzle: ThrowMuzzle {
            magazines[] = {"solar_60th_Sonic_Detonator"};
        };
    };
};
