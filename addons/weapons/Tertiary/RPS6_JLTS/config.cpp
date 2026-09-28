class CfgPatches {
    class solar_60th_weapons_RPS6_JLTS {
        units[] = {};
        weapons[] = {"solar_60th_RPS6_JLTS"};
        requiredVersion = 2.0;
        requiredAddons[] = {"JLTS_weapons_RPS6"};
    };
};

class CfgWeapons {
    // JLTS
    class JLTS_RPS6;

    class solar_60th_RPS6_JLTS: JLTS_RPS6 {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_RPS6_JLTS";
        displayName = "[60th] RPS-6 (JLTS)";
    };
};
