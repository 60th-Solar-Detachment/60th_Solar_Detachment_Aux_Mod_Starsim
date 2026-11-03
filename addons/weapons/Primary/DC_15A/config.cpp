#include "..\..\script_attachments.hpp"

class CowsSlot;
class MuzzleSlot;
class UnderBarrelSlot;

class CfgPatches {
    class solar_60th_weapons_DC_15A {
        units[] = {};
        weapons[] = {"solar_60th_DC15A", "solar_60th_DC15A_GL"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DC15A", "rri_armoury_weapons_dc15a", ATTACHMENT_ADDONS};
    };
};

// Its own SOB sights plus the DC-15L scope
#define OPTICS_DC15A OPTICS_SOB; \
    OPTICS_SOB_HOLOSIGHT; \
    3AS_optic_DC15L_F = 1

// Every mode each version lists in modes[], AI ranged modes included: RRI's rifle, and 3AS's GL
#define DECL_RRI_DC15A class WeaponSlotsInfo; class Single; class Burst
#define QUIET_RRI_DC15A QUIET(Single); QUIET(Burst)
#define DECL_DC15A class WeaponSlotsInfo; class Single; class single_medium_optics1; class single_far_optics2
#define QUIET_DC15A QUIET(Single); QUIET(single_medium_optics1); QUIET(single_far_optics2)

class CfgWeapons {
    // 3AS (GL) and Rowdy Rodent Industries Armoury (rifle, built on 3AS's)
    class 3AS_DC15A_Base_F;
    class 3AS_DC15A_F: 3AS_DC15A_Base_F {};
    class rri_armoury_weapon_DC15A: 3AS_DC15A_F { DECL_RRI_DC15A; };
    class 3AS_DC15A_GL: 3AS_DC15A_Base_F {
        DECL_DC15A;
        class GL_3GL_F;
    };

    // RRI's DC-15A: its own 60 round cells, single and burst, and a stun muzzle
    class solar_60th_DC15A: rri_armoury_weapon_DC15A {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15A";
        displayName = "[60th] DC-15A";
        SLOTS(OPTICS_DC15A,MUZZLES,BIPODS);
        QUIET_RRI_DC15A;
    };
    class solar_60th_DC15A_GL: 3AS_DC15A_GL {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15A_GL";
        displayName = "[60th] DC-15A GL";
        SLOTS(OPTICS_DC15A,MUZZLES,BIPODS);
        QUIET_DC15A;
        // 60th GL ammo (weapons/GL_Ammo) on top of what 3AS already allows
        class GL_3GL_F: GL_3GL_F {
            magazineWell[] = {"UGL_40x36", "3UGL_40x36", "3AS_3UGL_Magwell", "solar_60th_GL_Magwell"};
        };
    };
};
