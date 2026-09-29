class CfgPatches {
    class solar_60th_weapons_GL_Explosive {
        units[] = {};
        weapons[] = {};
        magazines[] = {"solar_60th_3Rnd_HE_Grenade_shell"};
        requiredVersion = 2.0;
        requiredAddons[] = {"A3_Weapons_F"};
    };
};

class CfgMagazines {
    // Vanilla
    class 3Rnd_HE_Grenade_shell;

    class solar_60th_3Rnd_HE_Grenade_shell: 3Rnd_HE_Grenade_shell {
        author = "Caleb";
        displayName = "[60th] 3Rnd HE Grenade";
        displayNameShort = "HE Grenade";
        descriptionShort = "Three 40mm high-explosive grenades.";
    };
};

// Every 60th GL rifle loads from solar_60th_GL_Magwell (see Primary/*/config.cpp)
class CfgMagazineWells {
    class solar_60th_GL_Magwell {
        solar_60th_Explosive[] = {"solar_60th_3Rnd_HE_Grenade_shell"};
    };
};
