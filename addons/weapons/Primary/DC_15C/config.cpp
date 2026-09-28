class CfgPatches {
    class solar_60th_weapons_DC_15C {
        units[] = {};
        weapons[] = {"solar_60th_DC15C", "solar_60th_DC15C_GL"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DC15C"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_DC15C_F;
    class 3AS_DC15C_GL;

    class solar_60th_DC15C: 3AS_DC15C_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15C";
        displayName = "[60th] DC-15C";
    };
    class solar_60th_DC15C_GL: 3AS_DC15C_GL {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15C_GL";
        displayName = "[60th] DC-15C GL";
    };
};
