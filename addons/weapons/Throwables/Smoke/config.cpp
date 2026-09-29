class CfgPatches {
    class solar_60th_weapons_Smoke {
        units[] = {};
        weapons[] = {};
        magazines[] = {
            "solar_60th_Smoke_White",
            "solar_60th_Smoke_Red",
            "solar_60th_Smoke_Green",
            "solar_60th_Smoke_Blue",
            "solar_60th_Smoke_Purple",
        };
        requiredVersion = 2.0;
        requiredAddons[] = {"IDA_Ammo"};
    };
};

class CfgMagazines {
    // IDA
    class IDA_grenade_Smoke_mag;
    class IDA_grenade_Smoke_Red_mag;
    class IDA_grenade_Smoke_Green_mag;
    class IDA_grenade_Smoke_Blue_mag;
    class IDA_grenade_Smoke_Purple_mag;

    class solar_60th_Smoke_White: IDA_grenade_Smoke_mag {
        author = "Caleb";
        displayName = "[60th] White Smoke Grenade";
        displayNameShort = "White Smoke";
        descriptionShort = "White smoke grenade. Long fuse, large cloud.";
    };

    class solar_60th_Smoke_Red: IDA_grenade_Smoke_Red_mag {
        author = "Caleb";
        displayName = "[60th] Red Smoke Grenade";
        displayNameShort = "Red Smoke";
        descriptionShort = "Red smoke grenade. Long fuse, large cloud.";
    };

    class solar_60th_Smoke_Green: IDA_grenade_Smoke_Green_mag {
        author = "Caleb";
        displayName = "[60th] Green Smoke Grenade";
        displayNameShort = "Green Smoke";
        descriptionShort = "Green smoke grenade. Long fuse, large cloud.";
    };

    class solar_60th_Smoke_Blue: IDA_grenade_Smoke_Blue_mag {
        author = "Caleb";
        displayName = "[60th] Blue Smoke Grenade";
        displayNameShort = "Blue Smoke";
        descriptionShort = "Blue smoke grenade. Long fuse, large cloud.";
    };

    class solar_60th_Smoke_Purple: IDA_grenade_Smoke_Purple_mag {
        author = "Caleb";
        displayName = "[60th] Purple Smoke Grenade";
        displayNameShort = "Purple Smoke";
        descriptionShort = "Purple smoke grenade. Long fuse, large cloud.";
    };
};

class CfgWeapons {
    class GrenadeLauncher;
    class Throw: GrenadeLauncher {
        muzzles[] += {"solar_60th_Smoke_Muzzle"};
        class ThrowMuzzle;
        class solar_60th_Smoke_Muzzle: ThrowMuzzle {
            magazines[] = {
                "solar_60th_Smoke_White",
                "solar_60th_Smoke_Red",
                "solar_60th_Smoke_Green",
                "solar_60th_Smoke_Blue",
                "solar_60th_Smoke_Purple",
            };
        };
    };
};
