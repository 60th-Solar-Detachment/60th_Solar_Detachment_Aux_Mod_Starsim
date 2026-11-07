class CfgPatches {
    class solar_60th_uniform_Backpacks {
        units[] = {
            "solar_60th_Backpack_Engineer",
            "solar_60th_Backpack_MiniLR",
            "solar_60th_Backpack_DemoLR",
            "solar_60th_Backpack_ARC",
            "solar_60th_Backpack_ARC_NoLR",
            "solar_60th_Backpack_Trooper",
            "solar_60th_Backpack_TrooperLR",
            "solar_60th_Jetpack_JT12",
            "solar_60th_Jetpack_JT12_Cadet",
            "solar_60th_Jetpack_Dawn",
            "solar_60th_Jetpack_JT12_CEN",
            "solar_60th_Jetpack_JT12_CEN_BPR",
            "solar_60th_Jetpack_JT12_CEN_Engineer",
            "solar_60th_Jetpack_Dawn_CEN"
        };
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_backpacks", "jen_jetpacks_core"};
    };
};

// Jenna's Jetpacks flight model, every Jenna value set.
// FUEL = tank size, HEAT = heat per key per second (overheat is at 40).
// The WPS jetpack models have no exhaust points, so Jenna puts its sparks and smoke on the trooper's back instead
// knd_isHeavyJetpack: House Kandosii Aux Mod blocks jetpacks while carrying a launcher whose magazines hold more than
// one shot (the PLX-1) unless the pack is a heavy one. Does nothing without KND
#define JEN_JETPACK(FUEL,HEAT) \
    jen_jetpacks_core_isJetpack = 1; \
    jen_jetpacks_core_fuelCapacity = FUEL; \
    jen_jetpacks_core_fuelCoef = 1; \
    jen_jetpacks_core_heatCoef = HEAT; \
    jen_jetpacks_core_coolCoef = 2.8; \
    jen_jetpacks_core_acceleration = 4; \
    jen_jetpacks_core_drag = 3; \
    jen_jetpacks_core_ascensionCoef = 0.9; \
    jen_jetpacks_core_jumpCoef = 1; \
    jen_jetpacks_core_strafeCoef = 1; \
    knd_isHeavyJetpack = 1

// 50 lb capacity (maximumLoad is in 0.1 lb units)
#define LOAD_50LB maximumLoad = 500

// RRI emergency beacon (ACE self-interaction). Ignored without RRI
#define RRI_BEACON rri_katarnOS_hasBeacon = 1

// TFAR long-range radio, same settings as the WPS long-range packs
#define TFAR_LR \
    tf_hasLRradio = 1; \
    tf_dialog = "JLTS_clone_lr_programmer_radio_dialog"; \
    tf_dialogUpdate = "call TFAR_fnc_updateLRDialogToChannel;"; \
    tf_encryptionCode = "tf_west_radio_code"; \
    tf_range = 35000; \
    tf_subtype = "digital_lr"

class CfgVehicles {
    // Wolfpack Studios
    class wps_backpacks_backpack_engineer;
    class wps_backpacks_backpack_mini_lr;
    class wps_backpacks_backpack_backpackattch1lr;
    class wps_backpacks_backpack_arc;
    class wps_backpacks_backpack_trooper;
    class wps_backpacks_backpack_trooper_lr;
    // The WPS jetpacks carry WPS's own jumppack (any class with WPC_jumppack in it, inherited or not), which would
    // fight Jenna's. So ours copy their model and texture onto the plain backpack they're built on instead
    class B_Kitbag_rgr;

    class solar_60th_Backpack_Engineer: wps_backpacks_backpack_engineer {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] Engineer Backpack";
        maximumLoad = 2000; // 200 lb capacity
        TFAR_LR;
    };
    // Mini-LR, Demolitions LR and ARC Pack keep WPS's long-range radio
    class solar_60th_Backpack_MiniLR: wps_backpacks_backpack_mini_lr {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] Mini-LR";
        LOAD_50LB;
    };
    class solar_60th_Backpack_DemoLR: wps_backpacks_backpack_backpackattch1lr {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] Demolitions LR";
        LOAD_50LB;
    };
    // ARC LR keeps the old class name, so saved loadouts, the arsenal kits and the ARC unit keep their radio
    class solar_60th_Backpack_ARC: wps_backpacks_backpack_arc {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] ARC LR";
        LOAD_50LB;
    };
    // Same pack without the long-range radio
    class solar_60th_Backpack_ARC_NoLR: solar_60th_Backpack_ARC {
        displayName = "[60th] ARC";
        tf_hasLRradio = 0;
    };
    // Trooper Backpack (no radio) and Trooper LR (keeps WPS's long-range radio)
    class solar_60th_Backpack_Trooper: wps_backpacks_backpack_trooper {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] Trooper Backpack";
        LOAD_50LB;
    };
    class solar_60th_Backpack_TrooperLR: wps_backpacks_backpack_trooper_lr {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] Trooper LR";
        LOAD_50LB;
    };

    // Billeted: JT-12 (WPS Mandalorian jetpack model), 300 fuel, heat 1.5 (overheats after ~34 s on one key, ~15 s on two)
    class solar_60th_Jetpack_JT12: B_Kitbag_rgr {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] JT-12 Jetpack (Billeted)";
        model = "\z\wps\addons\backpacks\Jetpack_Mandalorian.p3d";
        picture = "\z\wps\addons\backpacks\icons\IconMandalorianJumppack_co.paa";
        hiddenSelections[] = {"Camo1"};
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\Backpacks\data\60th_backpack_abn_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\wps\addons\backpacks\data\airborne\jetpack_mandalorian.rvmat"};
        LOAD_50LB;
        TFAR_LR;
        JEN_JETPACK(300,1.5);
    };
    // Cadet: JT-12 in WPS's texture, 200 fuel, heat 1.9 (overheats after ~25.5 s on one key, ~11.5 s on two)
    class solar_60th_Jetpack_JT12_Cadet: solar_60th_Jetpack_JT12 {
        displayName = "[60th] JT-12 Jetpack (Cadet)";
        hiddenSelectionsTextures[] = {"\z\wps\addons\backpacks\data\airborne\jetpack_mandalorian_co.paa"};
        jen_jetpacks_core_fuelCapacity = 200;
        jen_jetpacks_core_heatCoef = 1.9;
    };
    // Dawn: WPS Cody jetpack model, same flight as Billeted
    class solar_60th_Jetpack_Dawn: solar_60th_Jetpack_JT12 {
        displayName = "[60th] Dawn's Jetpack";
        model = "\z\wps\addons\backpacks\Jetpack_Cody.p3d";
        picture = "\z\wps\addons\backpacks\icons\IconCodyJumppack_co.paa";
        hiddenSelectionsTextures[] = {"\z\wps\addons\backpacks\data\airborne\jetpack_cody_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\wps\addons\backpacks\data\airborne\jetpack_cody.rvmat"};
    };

    // Developer: Centurios Jetpack System instead of Jenna's, on the plain backpack so Jenna doesn't pick them up too.
    // Flight, fuel and heat come from the Centurios CBA settings until each pack gets its own CJETPACK_* values
    class solar_60th_Jetpack_JT12_CEN: B_Kitbag_rgr {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] JT12 (CEN)";
        model = "\z\wps\addons\backpacks\Jetpack_Mandalorian.p3d";
        picture = "\z\wps\addons\backpacks\icons\IconMandalorianJumppack_co.paa";
        hiddenSelections[] = {"Camo1"};
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\Backpacks\data\60th_backpack_abn_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\wps\addons\backpacks\data\airborne\jetpack_mandalorian.rvmat"};
        LOAD_50LB;
        TFAR_LR;
        CJETPACK_isJetpack = 1;
        // Top (boost) speed 195 km/h, Centurios default 150. Every CEN pack below inherits it. Centurios caps all
        // flight at 55 m/s (~198 km/h) in its own code, so anything higher only shows on the HUD
        CJETPACK_boostMax = 195;
        // Tank 1000 (the Centurios maximum), 90 s of use before overheating and 90 s to cool (default 60 and 60)
        CJETPACK_fuelCapacity = 1000;
        CJETPACK_heatTime = 90;
        CJETPACK_coolTime = 90;
        // Flames lined up in game with the Centurios Tune setting
        CJETPACK_nozzleCount = 2;
        CJETPACK_nozzleOffsetLeft[] = {0, -0.04, 0.05};
        CJETPACK_nozzleOffsetRight[] = {0, -0.02, 0.05};
        CJETPACK_flameScale = 1;
    };
    // Same pack with RRI's BPR backpack rocket
    class solar_60th_Jetpack_JT12_CEN_BPR: solar_60th_Jetpack_JT12_CEN {
        displayName = "[60th] JT12 (CEN BPR)";
        rri_bpr_hasBPR = 1;
    };
    // Engineer: same pack with 200 lb capacity, like the Engineer Backpack
    class solar_60th_Jetpack_JT12_CEN_Engineer: solar_60th_Jetpack_JT12_CEN {
        displayName = "[60th] JT12 (CEN Engineer)";
        maximumLoad = 2000; // 200 lb capacity
    };
    class solar_60th_Jetpack_Dawn_CEN: solar_60th_Jetpack_JT12_CEN {
        displayName = "[60th] Dawn (CEN)";
        model = "\z\wps\addons\backpacks\Jetpack_Cody.p3d";
        picture = "\z\wps\addons\backpacks\icons\IconCodyJumppack_co.paa";
        hiddenSelectionsTextures[] = {"\z\wps\addons\backpacks\data\airborne\jetpack_cody_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\wps\addons\backpacks\data\airborne\jetpack_cody.rvmat"};
        // One centre nozzle on the Cody pack
        CJETPACK_nozzleCount = 1;
        CJETPACK_nozzleOffsetLeft[] = {0.005, -0.02, 0.07};
    };
};


// ACE Arsenal Extended: every backpack in one "Clone Backpacks" entry, one category per role
class XtdGearModels {
    class CfgVehicles {
        class solar_60th_Backpacks {
            label = "Clone Backpacks";
            author = "Caleb";
            options[] = { "Jetpacks", "ARC", "ARF", "Misc", "Developer" };

            class Jetpacks {
                label = "Jetpacks";
                values[] = { "JT12", "JT12_Cadet", "Dawn" };
                changeingame = 0;
                alwaysSelectable = 1;
                class JT12 { label = "JT-12 (Billeted)"; description = "Jetpack, full member"; };
                class JT12_Cadet { label = "JT-12 (Cadet)"; description = "Jetpack, cadet"; };
                class Dawn { label = "Dawn"; description = "Dawn's Jetpack"; };
            };
            class ARC {
                label = "ARC";
                values[] = { "ARC_LR", "ARC" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARC_LR { label = "ARC LR"; description = "ARC Pack, long-range radio"; };
                class ARC { label = "ARC"; description = "ARC Pack, no long-range radio"; };
            };
            class ARF {
                label = "ARF";
                values[] = { "DemoLR" };
                changeingame = 0;
                alwaysSelectable = 1;
                class DemoLR { label = "Demo LR"; description = "Demolitions, long-range radio"; };
            };
            class Misc {
                label = "Misc";
                values[] = { "Engineer", "Engineer_Atticus", "Trooper", "TrooperLR", "MiniLR" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Trooper { label = "Trooper"; description = "Trooper Backpack"; };
                class TrooperLR { label = "Trooper LR"; description = "Trooper Backpack, long-range radio"; };
                class MiniLR { label = "Mini-LR"; description = "Long-range radio"; };
                class Engineer { label = "Engineer"; description = "Engineer Backpack"; };
                class Engineer_Atticus { label = "Engineer (Atticus)"; description = "Atticus's Engineer Backpack"; };
            };
            class Developer {
                label = "Developer";
                values[] = { "JT12_CEN", "JT12_CEN_BPR", "JT12_CEN_Engineer", "Dawn_CEN" };
                changeingame = 0;
                alwaysSelectable = 1;
                class JT12_CEN { label = "JT12 (CEN)"; description = "Jetpack, Centurios Jetpack System"; };
                class JT12_CEN_BPR { label = "JT12 (CEN BPR)"; description = "Jetpack, Centurios Jetpack System, BPR rocket"; };
                class JT12_CEN_Engineer { label = "JT12 (CEN Engineer)"; description = "Jetpack, Centurios Jetpack System, 200 lb capacity"; };
                class Dawn_CEN { label = "Dawn (CEN)"; description = "Dawn's Jetpack, Centurios Jetpack System"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgVehicles {
        class solar_60th_Jetpack_JT12       { model = "solar_60th_Backpacks"; Jetpacks = "JT12"; };
        class solar_60th_Jetpack_JT12_Cadet { model = "solar_60th_Backpacks"; Jetpacks = "JT12_Cadet"; };
        class solar_60th_Jetpack_Dawn       { model = "solar_60th_Backpacks"; Jetpacks = "Dawn"; };
        class solar_60th_Jetpack_JT12_CEN     { model = "solar_60th_Backpacks"; Developer = "JT12_CEN"; };
        class solar_60th_Jetpack_JT12_CEN_BPR { model = "solar_60th_Backpacks"; Developer = "JT12_CEN_BPR"; };
        class solar_60th_Jetpack_JT12_CEN_Engineer { model = "solar_60th_Backpacks"; Developer = "JT12_CEN_Engineer"; };
        class solar_60th_Jetpack_Dawn_CEN     { model = "solar_60th_Backpacks"; Developer = "Dawn_CEN"; };
        class solar_60th_Backpack_ARC       { model = "solar_60th_Backpacks"; ARC = "ARC_LR"; };
        class solar_60th_Backpack_ARC_NoLR  { model = "solar_60th_Backpacks"; ARC = "ARC"; };
        class solar_60th_Backpack_MiniLR    { model = "solar_60th_Backpacks"; Misc = "MiniLR"; };
        class solar_60th_Backpack_Trooper   { model = "solar_60th_Backpacks"; Misc = "Trooper"; };
        class solar_60th_Backpack_TrooperLR { model = "solar_60th_Backpacks"; Misc = "TrooperLR"; };
        class solar_60th_Backpack_DemoLR    { model = "solar_60th_Backpacks"; ARF = "DemoLR"; };
        class solar_60th_Backpack_Engineer  { model = "solar_60th_Backpacks"; Misc = "Engineer"; };
    };
};
