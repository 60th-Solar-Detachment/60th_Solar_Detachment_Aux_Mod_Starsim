class CfgPatches {
    class solar_60th_weapons_RPS6_HP {
        units[] = {};
        weapons[] = {"solar_60th_RPS6_HP"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_RPS6HP"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_RPS6_HP;

    class solar_60th_RPS6_HP: 3AS_RPS6_HP {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_RPS6_HP";
        displayName = "[60th] RPS6 Heavy Projectile";
    };
};
