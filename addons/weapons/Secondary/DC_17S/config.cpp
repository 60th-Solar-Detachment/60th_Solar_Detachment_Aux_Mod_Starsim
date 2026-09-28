class CfgPatches {
    class solar_60th_weapons_DC_17S {
        units[] = {};
        weapons[] = {"solar_60th_DC17S", "solar_60th_DC17S_Dual"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DC17S"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_DC17S_F;
    class 3AS_DC17S_Dual_F;

    class solar_60th_DC17S: 3AS_DC17S_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC17S";
        displayName = "[60th] DC-17S";
    };

    class solar_60th_DC17S_Dual: 3AS_DC17S_Dual_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC17S_Dual";
        displayName = "[60th] DC-17S Dual";
    };
};
