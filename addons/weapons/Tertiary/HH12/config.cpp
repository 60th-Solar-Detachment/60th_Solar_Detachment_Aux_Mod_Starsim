class CfgPatches {
    class solar_60th_weapons_HH12 {
        units[] = {};
        weapons[] = {"solar_60th_HH12"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Imperial"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_HH12_F;

    class solar_60th_HH12: 3AS_HH12_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_HH12";
        displayName = "[60th] HH12 Rocket Launcher";
    };
};
