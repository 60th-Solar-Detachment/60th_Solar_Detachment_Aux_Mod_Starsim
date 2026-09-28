class CfgPatches {
    class solar_60th_uniform_Backpacks {
        units[] = {
            "solar_60th_Backpack_ARC",
            "solar_60th_Jetpack_JT12",
            "solar_60th_Radiopack_ReconRig",
            "solar_60th_Radiopack_ReconRig_AC",
            "solar_60th_ScoutPack",
            "solar_60th_ScoutPack_AC"
        };
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Republic_Characters_Backpacks", "JLTS_characters_CloneArmor2", "JLTS_jumppacks", "Indecisive_Armoury_units", "ls_activecamo"};
    };
};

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
    // JLTS
    class JLTS_Clone_jumppack_JT12;
    // Indecisive Armoury
    class IDA_Clone_Radiopack_ReconRig;
    class IDA_Clone_ScoutPack;

    class solar_60th_Backpack_ARC: 3AS_B_CloneARC_F {
        scope = 2;
        displayName = "[60th] Clone ARC Backpack";
        LOAD_50LB;
        TFAR_LR;
    };
    class solar_60th_Jetpack_JT12: JLTS_Clone_jumppack_JT12 {
        scope = 2;
        displayName = "[60th] Airborne Jetpack";
        LOAD_50LB;
        TFAR_LR;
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
                values[] = { "Airborne" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Airborne { label = "Airborne"; description = "Airborne Jetpack"; };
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
        class solar_60th_Jetpack_JT12      { model = "solar_60th_Backpacks"; Airborne = "Airborne"; };
        class solar_60th_Radiopack_ReconRig { model = "solar_60th_Backpacks"; ARF = "ARF_NCO"; };
        class solar_60th_ScoutPack         { model = "solar_60th_Backpacks"; ARF = "ARF"; };
    };
};
