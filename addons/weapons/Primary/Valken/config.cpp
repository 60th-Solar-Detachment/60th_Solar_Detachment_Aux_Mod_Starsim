#include "..\..\script_attachments.hpp"

class CowsSlot;
class MuzzleSlot;
class UnderBarrelSlot;

class CfgPatches {
    class solar_60th_weapons_Valken {
        units[] = {};
        weapons[] = {"solar_60th_Valken38X"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_Valken38X", ATTACHMENT_ADDONS};
    };
};

// VK38X and DC-15X scopes plus the SOB Holo-DMS
#define OPTICS_VALKEN 3AS_optic_VK38X_F = 1; \
    3AS_optic_DC15X_F = 1; \
    OPTICS_SOB_HDMS

#define DECL_VALKEN class WeaponSlotsInfo; class Single; class single_close_optics1; class single_medium_optics1; class single_far_optics2
#define QUIET_VALKEN QUIET(Single); QUIET(single_close_optics1); QUIET(single_medium_optics1); QUIET(single_far_optics2)

class CfgWeapons {
    // 3AS
    class 3AS_Valken38X_Base_F;
    class 3AS_Valken38X_F: 3AS_Valken38X_Base_F { DECL_VALKEN; };

    class solar_60th_Valken38X: 3AS_Valken38X_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_Valken38X";
        displayName = "[60th] Valken 38X";
        SLOTS(OPTICS_VALKEN,MUZZLES,BIPODS);
        QUIET_VALKEN;
    };
};
