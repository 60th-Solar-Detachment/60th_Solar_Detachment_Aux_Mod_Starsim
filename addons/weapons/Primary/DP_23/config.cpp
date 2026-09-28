class CfgPatches {
    class solar_60th_weapons_DP_23 {
        units[] = {};
        weapons[] = {"solar_60th_DP23", "solar_60th_DP23_GL"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DP23"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_DP23_F;
    class 3AS_DP23_GL;

    class solar_60th_DP23: 3AS_DP23_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DP23";
        displayName = "[60th] DP-23";
    };
    class solar_60th_DP23_GL: 3AS_DP23_GL {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DP23_GL";
        displayName = "[60th] DP-23 GL";
    };
};
