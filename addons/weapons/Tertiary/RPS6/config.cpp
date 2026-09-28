class CfgPatches {
    class solar_60th_weapons_RPS6 {
        units[] = {};
        weapons[] = {"solar_60th_RPS6"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_RPS6"};
    };
};

// CBA disposable: the arsenal item (solar_60th_RPS6, fake magazine) swaps to the loaded launcher on pickup, then to 3AS's used tube after firing
class CBA_DisposableLaunchers {
    solar_60th_RPS6_Loaded[] = {"solar_60th_RPS6", "3AS_RPS6_Used"};
};

class CfgWeapons {
    // 3AS
    class 3AS_RPS6_Base;
    class 3AS_RPS6_F;

    class solar_60th_RPS6_Loaded: 3AS_RPS6_Base {
        scope = 1;
        baseWeapon = "solar_60th_RPS6";
        displayName = "[60th] RPS6 Disposable";
    };
    class solar_60th_RPS6: 3AS_RPS6_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_RPS6";
        displayName = "[60th] RPS6 Disposable";
    };
};
