#include "..\..\script_attachments.hpp"

class MuzzleSlot;

class CfgPatches {
    class solar_60th_weapons_DC_15LE {
        units[] = {};
        weapons[] = {"solar_60th_DC15LE"};
        requiredVersion = 2.0;
        requiredAddons[] = {"rri_armoury_weapons_dc15le", ATTACHMENT_ADDONS};
    };
};

// The two muzzles it came with plus the DC17S suppressor
#define MUZZLES_DC15LE rri_armoury_weapons_dc15le_DC15LE_muzzle = 1; \
    3AS_muzzle_DC15LE_F = 1; \
    solar_60th_muzzle_DC17S_Suppressor = 1

class CfgWeapons {
    // Rowdy Rodent Industries Armoury (SOB), built on 3AS's DC-15A
    class 3AS_DC15A_Base_F;
    class 3AS_DC15A_F: 3AS_DC15A_Base_F {};
    class rri_armoury_weapon_DC15LE: 3AS_DC15A_F { class WeaponSlotsInfo; class Single; };

    // Keeps RRI's own scopes, the DC17S suppressor added to its muzzles
    class solar_60th_DC15LE: rri_armoury_weapon_DC15LE {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15LE";
        displayName = "[60th] DC-15LE";
        class WeaponSlotsInfo: WeaponSlotsInfo {
            class MuzzleSlot: MuzzleSlot {
                class compatibleItems {
                    MUZZLES_DC15LE;
                };
            };
        };
        QUIET(Single);
    };
};
