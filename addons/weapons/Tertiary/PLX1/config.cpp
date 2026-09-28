class CfgPatches {
    class solar_60th_weapons_PLX1 {
        units[] = {};
        weapons[] = {"solar_60th_PLX1"};
        requiredVersion = 2.0;
        requiredAddons[] = {"JLTS_weapons_PLX1", "3AS_Weapons_PLX1"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_PLX1_F;

    class solar_60th_PLX1: 3AS_PLX1_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_PLX1";
        displayName = "[60th] PLX-1 Guided Missile Launcher";
    };
};
