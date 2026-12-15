class CfgPatches {
    class solar_60th_equipment_BPR {
        units[] = {};
        weapons[] = {"solar_60th_BPR_AT"};
        requiredVersion = 2.06;
        requiredAddons[] = {"rri_bpr", "rri_armoury_props_munitions"};
    };
};

// RRI's BPR fires whatever rri_bpr_ammo the loaded item has. Own ammo so we can tune damage without touching RRI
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

    // RRI's is hit 1000, indirectHit 10, range 2, caliber 5
    class solar_60th_ammo_BPR_AT: rri_armoury_ammo_bpr_AT {
        author = "Caleb";
        hit = 3000;
        indirectHit = 20;
        indirectHitRange = 4;
        caliber = 10;
    };
};
