class CfgPatches {
    class solar_60th_weapons_NT {
        units[] = {};
        weapons[] = {"solar_60th_NT"};
        requiredVersion = 2.06;
        requiredAddons[] = {"rri_armoury_weapons_nt"};
    };
};

class CfgWeapons {
    // RRI (SOB)
    class rri_armoury_weapon_NT;

    class solar_60th_NT: rri_armoury_weapon_NT {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_NT";
        displayName = "[60th] NT-242";
        descriptionShort = "Heavy anti-material sniper rifle.";
        // AP and Precision only; the empty magwell stops the HE and EMP cells coming back in the arsenal
        magazines[] = {
            "rri_armoury_mag_NT_AP",
            "rri_armoury_mag_NT_Precision"
        };
        magwell[] = {};
    };
};
