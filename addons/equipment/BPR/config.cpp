class CfgPatches {
    class solar_60th_equipment_BPR {
        units[] = {};
        weapons[] = {"solar_60th_BPR_AT"};
        requiredVersion = 2.06;
        requiredAddons[] = {"rri_bpr", "rri_armoury_props_munitions"};
    };
};

// RRI's BPR (backpack rocket) takes any item with rri_bpr_isReloadItem = 1 and fires its rri_bpr_ammo. Works on any
// backpack with rri_bpr_hasBPR = 1. Load, arm and fire through ACE self-interaction > Equipment > BPR System or RRI's
// keybinds. Our rocket fires our own ammo so its damage can be tuned without touching RRI's
class CfgWeapons {
    class rri_armoury_weapon_bpr_AT;

    class solar_60th_BPR_AT: rri_armoury_weapon_bpr_AT {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] BPR AT Rocket";
        rri_bpr_ammo = "solar_60th_ammo_BPR_AT";
    };
};

class CfgAmmo {
    class rri_armoury_ammo_bpr_AT;

    // Harder hitting than RRI's (hit 1000, indirectHit 10, indirectHitRange 2, caliber 5)
    class solar_60th_ammo_BPR_AT: rri_armoury_ammo_bpr_AT {
        author = "Caleb";
        hit = 3000;
        indirectHit = 20;
        indirectHitRange = 4;
        caliber = 10;
    };
};
