class CfgPatches {
    class solar_60th_uniform_Vests {
        units[] = {};
        weapons[] = {
            "solar_60th_Vest_Airborne",
            "solar_60th_Vest_ARF",
            "solar_60th_Vest_ARC_Plates"
        };
        requiredVersion = 2.0;
        requiredAddons[] = {"Indecisive_Armoury_units", "ls_characters"};
    };
};

// Vest hitpoint protection, matching Legion Studios' invisible armour levels
// Body armour is left undefined (0) with passThrough 0.3, as in ls_vest_base
#define VEST_PROTECTION(ARMOUR,PASS) \
    class HitpointsProtectionInfo { \
        class Chest { \
            hitpointName = "HitChest"; \
            armor = ARMOUR; \
            passThrough = PASS; \
        }; \
        class Diaphragm { \
            hitpointName = "HitDiaphragm"; \
            armor = ARMOUR; \
            passThrough = PASS; \
        }; \
        class Abdomen { \
            hitpointName = "HitAbdomen"; \
            armor = ARMOUR; \
            passThrough = PASS; \
        }; \
        class Body { \
            hitpointName = "HitBody"; \
            passThrough = 0.3; \
        }; \
    }

class CfgWeapons {
    // Legion Studios
    class ls_vest_base;
    class ls_vest_invisible_armorLevel1: ls_vest_base {
        class ItemInfo;
    };
    class ls_vest_invisible_armorLevel2: ls_vest_invisible_armorLevel1 {
        class ItemInfo;
    };

    // Indecisive Armoury
    class IDA_vest_base;
    class IDA_ARC_Plates: IDA_vest_base {
        class ItemInfo;
    };

    // Level 1 - Airborne
    class solar_60th_Vest_Airborne: ls_vest_invisible_armorLevel1 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Airborne Vest";
        class ItemInfo: ItemInfo {
            containerClass = "Supply150";
            mass = 80;
            VEST_PROTECTION(8,0.5);
        };
    };
    // Level 2 - ARF
    class solar_60th_Vest_ARF: ls_vest_invisible_armorLevel2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] ARF Vest";
        class ItemInfo: ItemInfo {
            containerClass = "Supply150";
            mass = 80;
            VEST_PROTECTION(12,0.4);
        };
    };
    // Level 3 - ARC
    class solar_60th_Vest_ARC_Plates: IDA_ARC_Plates {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] ARC Armour Plates";
        class ItemInfo: ItemInfo {
            containerClass = "Supply150";
            mass = 80;
            VEST_PROTECTION(16,0.3);
        };
    };
};


// ACE Arsenal Extended: collapses every vest into one "Vests" entry
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Vests {
            label = "Vests";
            author = "Caleb";
            options[] = { "Type" };

            class Type {
                label = "Type";
                values[] = { "Airborne", "ARF", "ARC" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Airborne { label = "Airborne"; description = "Level 1 Vest"; };
                class ARF      { label = "ARF";      description = "Level 2 Vest"; };
                class ARC      { label = "ARC";      description = "Level 3 Vest"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Vest_Airborne { model = "solar_60th_Vests"; Type = "Airborne"; };
        class solar_60th_Vest_ARF      { model = "solar_60th_Vests"; Type = "ARF"; };
        class solar_60th_Vest_ARC_Plates { model = "solar_60th_Vests"; Type = "ARC"; };
    };
};
