class CfgPatches {
    class solar_60th_weapons_DC_15LE {
        units[] = {};
        weapons[] = {"solar_60th_DC15LE"};
        requiredVersion = 2.0;
        requiredAddons[] = {"rri_armoury_weapons_dc15le"};
    };
};

class CfgWeapons {
    // Rowdy Rodent Industries Armoury (SOB)
    class rri_armoury_weapon_DC15LE;

    class solar_60th_DC15LE: rri_armoury_weapon_DC15LE {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15LE";
        displayName = "[60th] DC-15LE";
    };
};
