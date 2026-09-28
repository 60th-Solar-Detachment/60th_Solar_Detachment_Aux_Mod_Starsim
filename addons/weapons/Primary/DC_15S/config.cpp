class CfgPatches {
    class solar_60th_weapons_DC_15S {
        units[] = {};
        weapons[] = {"solar_60th_DC15S", "solar_60th_DC15S_GL"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DC15S"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_DC15S_F;
    class 3AS_DC15S_GL;

    class solar_60th_DC15S: 3AS_DC15S_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15S";
        displayName = "[60th] DC-15S";
    };
    class solar_60th_DC15S_GL: 3AS_DC15S_GL {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15S_GL";
        displayName = "[60th] DC-15S GL";
    };
};
