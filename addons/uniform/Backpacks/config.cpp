class CfgPatches {
    class solar_60th_uniform_Backpacks {
        units[] = {
            "solar_60th_Backpack_ARC",
            "solar_60th_Jetpack_JT12",
            "solar_60th_Jetpack_JT12_Cadet",
            "solar_60th_Jetpack_CDV_Dawn",
            "solar_60th_Radiopack_ReconRig",
            "solar_60th_Radiopack_ReconRig_AC",
            "solar_60th_ScoutPack",
            "solar_60th_ScoutPack_AC"
        };
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Republic_Characters_Backpacks", "ls_characters_clone", "jen_jetpacks_core", "Indecisive_Armoury_units", "ls_activecamo"};
    };
};

// Jenna's Jetpacks flight model. Turns off LS's NSM jumppack and sets every Jenna value.
// FUEL = tank size, HEAT = heat per key per second (overheat is at 40).
// Exhaust points (jen_jetpacks_core_particlePoints) are set in each class: an array's commas would split the macro arguments.
#define JEN_JETPACK(FUEL,HEAT) \
    NSM_jumppack_is_jumppack = 0; \
    jen_jetpacks_core_isJetpack = 1; \
    jen_jetpacks_core_fuelCapacity = FUEL; \
    jen_jetpacks_core_fuelCoef = 1; \
    jen_jetpacks_core_heatCoef = HEAT; \
    jen_jetpacks_core_coolCoef = 2.8; \
    jen_jetpacks_core_acceleration = 4; \
    jen_jetpacks_core_drag = 3; \
    jen_jetpacks_core_ascensionCoef = 0.9; \
    jen_jetpacks_core_jumpCoef = 1; \
    jen_jetpacks_core_strafeCoef = 1


// LS active camo: blank texture + LS's active camo material
#define AC_TEX "\ls\core\addons\data\textures\blank_ca.paa"
#define AC_MAT "\ls\core\addons\data\materials\activeCamo.rvmat"

// 50 lb capacity (maximumLoad is in 0.1 lb units)
#define LOAD_50LB maximumLoad = 500

// TFAR long-range radio, same settings as IDA's Clone Radiopack
#define TFAR_LR \
    tf_hasLRradio = 1; \
    tf_dialog = "anprc155_radio_dialog"; \
    tf_dialogUpdate = "call TFAR_fnc_updateLRDialogToChannel;"; \
    tf_encryptionCode = "tf_west_radio_code"; \
    tf_range = 12000; \
    tf_subtype = "digital_lr"

class CfgVehicles {
    // 3AS
    class 3AS_B_CloneARC_F;
    // Legion Studios
    class ls_cloneBackpack_jt12;
    class ls_cloneBackpack_cdv;
    // Indecisive Armoury
    class IDA_Clone_Radiopack_ReconRig;
    class IDA_Clone_ScoutPack;

    class solar_60th_Backpack_ARC: 3AS_B_CloneARC_F {
        scope = 2;
        displayName = "[60th] Clone ARC Backpack";
        LOAD_50LB;
        TFAR_LR;
    };
    // Billeted: JT-12, 300 fuel, heat 1.5 (overheats after ~34 s on one key, ~15 s on two)
    class solar_60th_Jetpack_JT12: ls_cloneBackpack_jt12 {
        scope = 2;
        displayName = "[60th] Airborne Jetpack (Billeted)";
        LOAD_50LB;
        TFAR_LR;
        JEN_JETPACK(300,1.5);
        jen_jetpacks_core_particlePoints[] = {"effect_left", "effect_right"};
    };
    // Cadet: JT-12, 200 fuel, heat 1.9 (overheats after ~25.5 s on one key, ~11.5 s on two)
    class solar_60th_Jetpack_JT12_Cadet: solar_60th_Jetpack_JT12 {
        displayName = "[60th] Airborne Jetpack (Cadet)";
        jen_jetpacks_core_fuelCapacity = 200;
        jen_jetpacks_core_heatCoef = 1.9;
    };
    // Dawn: CDV, same flight as Billeted
    class solar_60th_Jetpack_CDV_Dawn: ls_cloneBackpack_cdv {
        scope = 2;
        displayName = "[60th] Airborne Jetpack (Dawn)";
        LOAD_50LB;
        TFAR_LR;
        JEN_JETPACK(300,1.5);
        jen_jetpacks_core_particlePoints[] = {"effect_center"};
    };

    class solar_60th_Radiopack_ReconRig: IDA_Clone_Radiopack_ReconRig {
        scope = 2;
        displayName = "[60th] ARF Radiopack + Recon Rig";
        LOAD_50LB;
        ls_activeCamo_camoItem = "solar_60th_Radiopack_ReconRig_AC"; // LS active camo version
    };
    class solar_60th_ScoutPack: IDA_Clone_ScoutPack {
        scope = 2;
        displayName = "[60th] ARF Scout Pack";
        LOAD_50LB;
        ls_activeCamo_camoItem = "solar_60th_ScoutPack_AC"; // LS active camo version
    };

    // Active Camo versions. IDA shows each part by giving its slot a texture, so only the visible slots get camo
    class solar_60th_Radiopack_ReconRig_AC: solar_60th_Radiopack_ReconRig {
        scope = 1;
        scopeArsenal = 0; // hide from the arsenal (scope 1 alone is not enough, IDA sets scopeArsenal = 2)
        hiddenSelectionsTextures[] = {
            AC_TEX, // BackBoxes
            "", "", "",
            AC_TEX, // RadioPack
            ""
        };
        hiddenSelectionsMaterials[] = {
            AC_MAT, // BackBoxes
            "", "", "",
            AC_MAT, // RadioPack
            ""
        };
    };
    class solar_60th_ScoutPack_AC: solar_60th_ScoutPack {
        scope = 1;
        scopeArsenal = 0; // hide from the arsenal (scope 1 alone is not enough, IDA sets scopeArsenal = 2)
        hiddenSelectionsTextures[] = {
            "", "", "", "", "",
            AC_TEX  // ScoutPack
        };
        hiddenSelectionsMaterials[] = {
            "", "", "", "", "",
            AC_MAT  // ScoutPack
        };
    };
};


// ACE Arsenal Extended: collapses every clone backpack into one "Clone Backpacks" entry
class XtdGearModels {
    class CfgVehicles {
        class solar_60th_Backpacks {
            label = "Clone Backpacks";
            author = "Caleb";
            options[] = { "ARC", "Airborne", "ARF"};

            class ARC {
                label = "ARC Backpack";
                values[] = { "ARC" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARC { label = "ARC"; description = "ARC Backpack"; };
            };
            class Airborne {
                label = "Airborne Jetpack";
                values[] = { "Billeted", "Cadet", "Dawn" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Billeted { label = "Billeted"; description = "JT-12 Full Member Variant"; };
                class Cadet { label = "Cadet"; description = "JT-12 Cadet Variant"; };
                class Dawn { label = "Dawn"; description = "CDV for the cool guy"; };
            };
            class ARF {
                label = "ARF Recon Rig";
                values[] = { "ARF", "ARF_NCO" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARF { label = "ARF"; description = "ARF Scout Pack"; };
                class ARF_NCO { label = "ARF NCO"; description = "ARF Radiopack + Recon Rig"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgVehicles {
        class solar_60th_Backpack_ARC      { model = "solar_60th_Backpacks"; ARC = "ARC"; };
        class solar_60th_Jetpack_JT12       { model = "solar_60th_Backpacks"; Airborne = "Billeted"; };
        class solar_60th_Jetpack_JT12_Cadet { model = "solar_60th_Backpacks"; Airborne = "Cadet"; };
        class solar_60th_Jetpack_CDV_Dawn   { model = "solar_60th_Backpacks"; Airborne = "Dawn"; };
        class solar_60th_Radiopack_ReconRig { model = "solar_60th_Backpacks"; ARF = "ARF_NCO"; };
        class solar_60th_ScoutPack         { model = "solar_60th_Backpacks"; ARF = "ARF"; };
    };
};
