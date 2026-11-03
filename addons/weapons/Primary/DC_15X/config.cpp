#include "..\..\script_attachments.hpp"

class CowsSlot;
class MuzzleSlot;
class UnderBarrelSlot;

class CfgPatches {
    class solar_60th_weapons_DC_15X {
        units[] = {};
        weapons[] = {"solar_60th_DC15X"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DC15X", ATTACHMENT_ADDONS};
    };
};

// Imperial Marksman, VK38X and DC-15X scopes plus the SOB Holo-DMS
#define OPTICS_DC15X 3AS_Imp_Optic_4 = 1; \
    3AS_optic_VK38X_F = 1; \
    3AS_optic_DC15X_F = 1; \
    OPTICS_SOB_HDMS

// The bipod it already accepted, kept alongside the 60th ones
#define BIPODS_DC15X BIPODS; 3AS_bipod_DC15X_F = 1

#define DECL_DC15X class WeaponSlotsInfo; class Single; class far_optic1; class medium_optic2; class far_optic2
#define QUIET_DC15X QUIET(Single); QUIET(far_optic1); QUIET(medium_optic2); QUIET(far_optic2)

class CfgWeapons {
    // 3AS
    class 3AS_DC15X_Base_F;
    class 3AS_DC15X_F: 3AS_DC15X_Base_F { DECL_DC15X; };

    class solar_60th_DC15X: 3AS_DC15X_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15X";
        displayName = "[60th] DC-15X";
        SLOTS(OPTICS_DC15X,MUZZLES,BIPODS_DC15X);
        QUIET_DC15X;
    };
};
