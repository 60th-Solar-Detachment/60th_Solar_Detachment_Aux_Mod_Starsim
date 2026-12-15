class CfgPatches {
    class solar_60th_weapons_T21 {
        units[] = {};
        weapons[] = {"solar_60th_T21"};
        requiredVersion = 2.0;
        requiredAddons[] = {"SFA_Weapons_N", "rri_armoury_weapons_core"};
    };
};

class CowsSlot;

class CfgWeapons {
    // StarForge Armory's T-20 rifle model
    class SFA_rifle_base;
    class SFA_T20_rifle: SFA_rifle_base {
        class WeaponSlotsInfo;
        class Single;
        class close;
        class short;
        class medium;
    };

    // SFA's T-20 is semi/burst. we add full auto (semi sound, burst ROF) and drop burst. AI uses full auto
    class solar_60th_T21: SFA_T20_rifle {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_T21";
        displayName = "[60th] T-21";
        modes[] = {"FullAuto", "Single", "close", "short", "medium"};
        class FullAuto: Single {
            displayName = "Full Auto";
            textureType = "fullAuto";
            autoFire = 1;
            burst = 1;
            reloadTime = 0.105;
        };
        class close: close {
            autoFire = 1;
        };
        class short: short {
            autoFire = 1;
        };
        class medium: medium {
            autoFire = 1;
        };
        // SOB Holo-MRCO/MRD/RCO instead of SFA's holo
        class WeaponSlotsInfo: WeaponSlotsInfo {
            class CowsSlot: CowsSlot {
                compatibleItems[] = {
                    "rri_armoury_weapons_core_HMRCO_Blue", "rri_armoury_weapons_core_HMRCO_Green", "rri_armoury_weapons_core_HMRCO_Red",
                    "rri_armoury_weapons_core_HMRD_Blue", "rri_armoury_weapons_core_HMRD_Green", "rri_armoury_weapons_core_HMRD_Red",
                    "rri_armoury_weapons_core_HRCO_Blue", "rri_armoury_weapons_core_HRCO_Green", "rri_armoury_weapons_core_HRCO_Red"
                };
            };
        };
    };
};
