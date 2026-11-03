#include "..\..\script_attachments.hpp"

class CowsSlot;
class MuzzleSlot;
class UnderBarrelSlot;

class CfgPatches {
    class solar_60th_weapons_Scattergun {
        units[] = {};
        weapons[] = {"solar_60th_Scattergun"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Weapons_Scattergun", ATTACHMENT_ADDONS};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_ScatterGun_Base_F;
    class 3AS_ScatterGun_F: 3AS_ScatterGun_Base_F { class WeaponSlotsInfo; class Single; };

    // No scopes
    class solar_60th_Scattergun: 3AS_ScatterGun_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_Scattergun";
        displayName = "[60th] Scattergun";
        SLOTS_NO_OPTICS(MUZZLES,BIPODS);
        QUIET(Single);
    };
};
