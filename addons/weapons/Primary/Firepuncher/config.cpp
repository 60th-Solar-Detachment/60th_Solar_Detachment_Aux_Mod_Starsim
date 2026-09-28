class CfgPatches {
    class solar_60th_weapons_Firepuncher {
        units[] = {};
        weapons[] = {"solar_60th_Firepuncher"};
        requiredVersion = 2.0;
        requiredAddons[] = {"ls_weapons_firepuncher"};
    };
};

class CfgWeapons {
    // Legion Studios
    class ls_weapon_firepuncher;

    class solar_60th_Firepuncher: ls_weapon_firepuncher {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_Firepuncher";
        displayName = "[60th] 773 Firepuncher";
    };
};
