class CfgPatches {
    class solar_60th_weapons_T21 {
        units[] = {};
        weapons[] = {"solar_60th_T21"};
        requiredVersion = 2.0;
        requiredAddons[] = {"SFA_Weapons_N", "mti_armoury_weapons_core"};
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

    // Full auto and semi: SFA's T-20 has semi and burst, so this adds a full auto mode (semi's sound and accuracy,
    // burst's rate of fire), keeps SFA's semi and drops burst. The AI modes fire full auto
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
        // Scopes: SOB (MokTech) Holo-MRCO, Holo-MRD and Holo-RCO in blue, green and red, in place of SFA's holosight
        class WeaponSlotsInfo: WeaponSlotsInfo {
            class CowsSlot: CowsSlot {
                compatibleItems[] = {
                    "mti_armoury_weapons_core_HMRCO_Blue", "mti_armoury_weapons_core_HMRCO_Green", "mti_armoury_weapons_core_HMRCO_Red",
                    "mti_armoury_weapons_core_HMRD_Blue", "mti_armoury_weapons_core_HMRD_Green", "mti_armoury_weapons_core_HMRD_Red",
                    "mti_armoury_weapons_core_HRCO_Blue", "mti_armoury_weapons_core_HRCO_Green", "mti_armoury_weapons_core_HRCO_Red"
                };
            };
        };
    };
};
