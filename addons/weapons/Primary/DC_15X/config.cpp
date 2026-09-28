class CfgPatches {
    class solar_60th_weapons_DC_15X {
        units[] = {};
        weapons[] = {"solar_60th_DC15X"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DC15X"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_DC15X_F;

    class solar_60th_DC15X: 3AS_DC15X_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15X";
        displayName = "[60th] DC-15X";
    };
};
