#include "..\..\script_attachments.hpp"

class CowsSlot;
class MuzzleSlot;
class UnderBarrelSlot;

class CfgPatches {
    class solar_60th_weapons_Firepuncher {
        units[] = {};
        weapons[] = {"solar_60th_Firepuncher"};
        requiredVersion = 2.0;
        requiredAddons[] = {"ls_weapons_firepuncher", ATTACHMENT_ADDONS};
    };
};

// The bipod it already accepted, kept alongside the 60th ones
#define BIPODS_FIREPUNCHER BIPODS; bipod_01_F_blk = 1

class CfgWeapons {
    // Legion Studios
    class ls_weapon_firepuncher_base;
    class ls_weapon_firepuncher: ls_weapon_firepuncher_base { class WeaponSlotsInfo; };

    // No scopes and no DC17S muzzle. Not suppressed, so its modes keep their sound
    class solar_60th_Firepuncher: ls_weapon_firepuncher {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_Firepuncher";
        displayName = "[60th] 773 Firepuncher";
        SLOTS_NO_OPTICS(MUZZLES_NO_DC17S,BIPODS_FIREPUNCHER);
    };
};
