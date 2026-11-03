#include "..\..\script_attachments.hpp"

class CowsSlot;
class MuzzleSlot;
class UnderBarrelSlot;

class CfgPatches {
    class solar_60th_weapons_DC_15C {
        units[] = {};
        weapons[] = {"solar_60th_DC15C", "solar_60th_DC15C_GL"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DC15C", ATTACHMENT_ADDONS};
    };
};

// SOB scopes and Holosight, plus the DC-15L and DC-15C scopes
#define OPTICS_DC15C OPTICS_SOB; \
    OPTICS_SOB_HOLOSIGHT; \
    3AS_optic_DC15L_F = 1; \
    3AS_optic_DC15C_F = 1

class CfgWeapons {
    // 3AS
    class 3AS_DC15C_Base_F;
    class 3AS_DC15C_F: 3AS_DC15C_Base_F { DECL_DC15S; };
    class 3AS_DC15C_GL: 3AS_DC15C_Base_F {
        DECL_DC15S;
        class GL_3GL_F;
    };

    class solar_60th_DC15C: 3AS_DC15C_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15C";
        displayName = "[60th] DC-15C";
        SLOTS(OPTICS_DC15C,MUZZLES,BIPODS);
        QUIET_DC15S;
    };
    class solar_60th_DC15C_GL: 3AS_DC15C_GL {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15C_GL";
        displayName = "[60th] DC-15C GL";
        SLOTS(OPTICS_DC15C,MUZZLES,BIPODS);
        QUIET_DC15S;
        // 60th GL ammo (weapons/GL_Ammo) on top of what 3AS already allows
        class GL_3GL_F: GL_3GL_F {
            magazineWell[] = {"UGL_40x36", "3UGL_40x36", "3AS_3UGL_Magwell", "solar_60th_GL_Magwell"};
        };
    };
};
