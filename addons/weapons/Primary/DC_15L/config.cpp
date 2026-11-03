#include "..\..\script_attachments.hpp"

class CowsSlot;
class MuzzleSlot;
class UnderBarrelSlot;

class CfgPatches {
    class solar_60th_weapons_DC_15L {
        units[] = {};
        weapons[] = {"solar_60th_DC15L"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DC15L", ATTACHMENT_ADDONS};
    };
};

// DC-15L and DC-15C scopes plus the SOB scopes
#define OPTICS_DC15L 3AS_optic_DC15L_F = 1; \
    3AS_optic_DC15C_F = 1; \
    OPTICS_SOB

#define DECL_DC15L class WeaponSlotsInfo; class FullAuto; class close; class short; class medium; class far_optic1; class far_optic2
#define QUIET_DC15L QUIET(FullAuto); QUIET(close); QUIET(short); QUIET(medium); QUIET(far_optic1); QUIET(far_optic2)

class CfgWeapons {
    // 3AS
    class 3AS_DC15L_Base_F;
    class 3AS_DC15L_F: 3AS_DC15L_Base_F { DECL_DC15L; };

    // No DC17S muzzle
    class solar_60th_DC15L: 3AS_DC15L_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15L";
        displayName = "[60th] DC-15L";
        SLOTS(OPTICS_DC15L,MUZZLES_NO_DC17S,BIPODS);
        QUIET_DC15L;
    };
};
