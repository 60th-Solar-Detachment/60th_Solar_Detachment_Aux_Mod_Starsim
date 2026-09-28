class CfgPatches {
    class solar_60th_weapons_DC_15SA {
        units[] = {};
        weapons[] = {"solar_60th_DC15SA"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_DC15SA"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_pistol_DC15SA_F;

    class solar_60th_DC15SA: 3AS_pistol_DC15SA_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15SA";
        displayName = "[60th] DC-15SA";
    };
};
