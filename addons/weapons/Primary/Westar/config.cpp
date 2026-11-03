#include "..\..\script_attachments.hpp"

class CowsSlot;
class MuzzleSlot;
class UnderBarrelSlot;

class CfgPatches {
    class solar_60th_weapons_Westar {
        units[] = {};
        weapons[] = {"solar_60th_WestarM5", "solar_60th_WestarM5_GL"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_WestarM5", ATTACHMENT_ADDONS};
    };
};

// The 3AS scopes it had, plus the SOB scopes
#define OPTICS_WESTAR 3AS_optic_DC15X_F = 1; \
    3AS_Imp_Optic_2 = 1; \
    3AS_Imp_Optic_DLT19x = 1; \
    3AS_Imp_Optic_3 = 1; \
    3AS_Imp_Optic_4 = 1; \
    3AS_Imp_Optic_1 = 1; \
    3AS_optic_VK38X_F = 1; \
    3AS_Optic_Scope_WestarM5 = 1; \
    3AS_optic_DC15C_F = 1; \
    3AS_optic_DC15L_F = 1; \
    OPTICS_SOB

#define DECL_WESTAR class WeaponSlotsInfo; class Single; class Burst; class FullAuto
#define QUIET_WESTAR QUIET(Single); QUIET(Burst); QUIET(FullAuto)

class CfgWeapons {
    // 3AS
    class 3AS_WestarM5_Base_F;
    class 3AS_WestarM5_F: 3AS_WestarM5_Base_F { DECL_WESTAR; };
    class 3AS_WestarM5_GL: 3AS_WestarM5_Base_F {
        DECL_WESTAR;
        class 3AS_WestarM5_GL_F;
    };

    class solar_60th_WestarM5: 3AS_WestarM5_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_WestarM5";
        displayName = "[60th] Westar-M5";
        SLOTS(OPTICS_WESTAR,MUZZLES,BIPODS);
        QUIET_WESTAR;
    };
    class solar_60th_WestarM5_GL: 3AS_WestarM5_GL {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_WestarM5_GL";
        displayName = "[60th] Westar-M5 GL";
        SLOTS(OPTICS_WESTAR,MUZZLES,BIPODS);
        QUIET_WESTAR;
        // 60th GL ammo (weapons/GL_Ammo) on top of what 3AS already allows
        class 3AS_WestarM5_GL_F: 3AS_WestarM5_GL_F {
            magazineWell[] = {"solar_60th_GL_Magwell"};
        };
    };
};
