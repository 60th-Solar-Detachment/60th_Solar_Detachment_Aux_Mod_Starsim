class CfgPatches {
    class solar_60th_weapons_Westar {
        units[] = {};
        weapons[] = {"solar_60th_WestarM5", "solar_60th_WestarM5_GL"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_WestarM5"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_WestarM5_F;
    class 3AS_WestarM5_GL;

    class solar_60th_WestarM5: 3AS_WestarM5_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_WestarM5";
        displayName = "[60th] Westar-M5";
    };
    class solar_60th_WestarM5_GL: 3AS_WestarM5_GL {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_WestarM5_GL";
        displayName = "[60th] Westar-M5 GL";
    };
};
