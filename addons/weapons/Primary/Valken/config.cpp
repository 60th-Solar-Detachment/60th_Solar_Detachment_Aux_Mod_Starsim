class CfgPatches {
    class solar_60th_weapons_Valken {
        units[] = {};
        weapons[] = {"solar_60th_Valken38X"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_Valken38X"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_Valken38X_F;

    class solar_60th_Valken38X: 3AS_Valken38X_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_Valken38X";
        displayName = "[60th] Valken 38X";
    };
};
