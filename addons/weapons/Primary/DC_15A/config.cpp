class CfgPatches {
    class solar_60th_weapons_DC_15A {
        units[] = {};
        weapons[] = {"solar_60th_DC15A", "solar_60th_DC15A_GL"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DC15A", "rri_armoury_weapons_dc15a"};
    };
};

class CfgWeapons {
    // 3AS (GL) and Rowdy Rodent Industries Armoury (rifle)
    class rri_armoury_weapon_DC15A;
    class 3AS_DC15A_Base_F;
    class 3AS_DC15A_GL: 3AS_DC15A_Base_F {
        class GL_3GL_F;
    };

    // RRI's DC-15A: its own 60 round cells, single and burst, and a stun muzzle
    class solar_60th_DC15A: rri_armoury_weapon_DC15A {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15A";
        displayName = "[60th] DC-15A";
    };
    class solar_60th_DC15A_GL: 3AS_DC15A_GL {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15A_GL";
        displayName = "[60th] DC-15A GL";
        // 60th GL ammo (weapons/GL_Ammo) on top of what 3AS already allows
        class GL_3GL_F: GL_3GL_F {
            magazineWell[] = {"UGL_40x36", "3UGL_40x36", "3AS_3UGL_Magwell", "solar_60th_GL_Magwell"};
        };
    };
};
