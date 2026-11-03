#include "..\..\script_attachments.hpp"

class CowsSlot;
class MuzzleSlot;
class UnderBarrelSlot;

class CfgPatches {
    class solar_60th_weapons_DP_23 {
        units[] = {};
        weapons[] = {"solar_60th_DP23", "solar_60th_DP23_GL"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Republic_DP23", ATTACHMENT_ADDONS};
    };
};

// SOB scopes only
#define OPTICS_DP23 OPTICS_SOB

#define DECL_DP23 class WeaponSlotsInfo; class Single; class Single_close; class Single_far
#define QUIET_DP23 QUIET(Single); QUIET(Single_close); QUIET(Single_far)

class CfgWeapons {
    // 3AS
    class 3AS_DP23_Base_F;
    class 3AS_DP23_F: 3AS_DP23_Base_F { DECL_DP23; };
    class 3AS_DP23_GL: 3AS_DP23_Base_F { DECL_DP23; };

    class solar_60th_DP23: 3AS_DP23_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DP23";
        displayName = "[60th] DP-23";
        SLOTS(OPTICS_DP23,MUZZLES,BIPODS);
        QUIET_DP23;
    };
    class solar_60th_DP23_GL: 3AS_DP23_GL {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DP23_GL";
        displayName = "[60th] DP-23 GL";
        SLOTS(OPTICS_DP23,MUZZLES,BIPODS);
        QUIET_DP23;
    };
};
