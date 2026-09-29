class CfgPatches {
    class solar_60th_weapons_DC_15S {
        units[] = {};
        weapons[] = {"solar_60th_DC15S", "solar_60th_DC15S_GL"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DC15S"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_DC15S_F;
    class 3AS_DC15S_Base_F;
    class 3AS_DC15S_GL: 3AS_DC15S_Base_F {
        class GL_1GL_F;
    };

    class solar_60th_DC15S: 3AS_DC15S_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15S";
        displayName = "[60th] DC-15S";
    };
    class solar_60th_DC15S_GL: 3AS_DC15S_GL {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15S_GL";
        displayName = "[60th] DC-15S GL";
        // 60th GL ammo (weapons/GL_Ammo) on top of what 3AS already allows
        class GL_1GL_F: GL_1GL_F {
            magazineWell[] = {"UGL_40x36", "3AS_1UGL_Magwell", "solar_60th_GL_Magwell"};
        };
    };
};
