#include "..\..\script_attachments.hpp"

class CowsSlot;

class CfgPatches {
    class solar_60th_weapons_DC_19 {
        units[] = {};
        weapons[] = {"solar_60th_DC19"};
        requiredVersion = 2.06;
        requiredAddons[] = {"ShadowLegion_Aux_Weapons", ATTACHMENT_ADDONS};
    };
};

class CfgWeapons {
    // Shadow Legion Armory. Keeps its own muzzles (suppressor module, bayonet), rails and stun muzzle. Its fold
    // keybind only knows Shadow Legion's own class names, so ours doesn't fold
    class Rifle_Base_F;
    class ShdwCmpny_DC19_F: Rifle_Base_F { class WeaponSlotsInfo; };

    class solar_60th_DC19: ShdwCmpny_DC19_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC19";
        displayName = "[60th] DC-19";
        // Shadow Legion's scopes swapped for the SOB (RRI) scopes the 60th arsenal has
        class WeaponSlotsInfo: WeaponSlotsInfo {
            class CowsSlot: CowsSlot {
                compatibleItems[] = {
                    "rri_armoury_weapons_core_HMRCO_Blue",
                    "rri_armoury_weapons_core_HMRCO_Green",
                    "rri_armoury_weapons_core_HMRCO_Red",
                    "rri_armoury_weapons_core_HMRD_Blue",
                    "rri_armoury_weapons_core_HMRD_Green",
                    "rri_armoury_weapons_core_HMRD_Red",
                    "rri_armoury_weapons_core_HRCO_Blue",
                    "rri_armoury_weapons_core_HRCO_Green",
                    "rri_armoury_weapons_core_HRCO_Red",
                    "rri_armoury_weapons_core_Holo_Blue",
                    "rri_armoury_weapons_core_Holo_Green",
                    "rri_armoury_weapons_core_Holo_Red",
                    "rri_armoury_weapons_core_HDMS_Blue",
                    "rri_armoury_weapons_core_HDMS_Green",
                    "rri_armoury_weapons_core_HDMS_Red"
                };
            };
        };
    };
};
