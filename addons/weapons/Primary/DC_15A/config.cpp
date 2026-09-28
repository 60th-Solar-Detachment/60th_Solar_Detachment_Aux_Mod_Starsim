class CfgPatches {
    class solar_60th_weapons_DC_15A {
        units[] = {};
        weapons[] = {"solar_60th_DC15A", "solar_60th_DC15A_GL"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DC15A"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_DC15A_F;
    class 3AS_DC15A_GL;

    class solar_60th_DC15A: 3AS_DC15A_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15A";
        displayName = "[60th] DC-15A";
    };
    class solar_60th_DC15A_GL: 3AS_DC15A_GL {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15A_GL";
        displayName = "[60th] DC-15A GL";
    };
};
