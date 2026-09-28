class CfgPatches {
    class solar_60th_weapons_DC_15L {
        units[] = {};
        weapons[] = {"solar_60th_DC15L"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DC15L"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_DC15L_F;

    class solar_60th_DC15L: 3AS_DC15L_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15L";
        displayName = "[60th] DC-15L";
    };
};
