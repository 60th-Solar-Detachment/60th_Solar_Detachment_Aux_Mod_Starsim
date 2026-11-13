// Old patch names, kept so other addons (units, equipment) and missions made before the <Role>\<Item> split still
// load. Each one requires the configs that replaced it
class CfgPatches {
    class solar_60th_uniform_Headgear {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {};
    };
    class solar_60th_uniform_Uniforms {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {};
    };
    class solar_60th_uniform_Vests {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Universal_Vest", "solar_60th_uniform_Airborne_Vest", "solar_60th_uniform_ARC_Vest", "solar_60th_uniform_Command_Vest", "solar_60th_uniform_ARF_Vest", "solar_60th_uniform_Pilot_Vest"};
    };
    class solar_60th_uniform_Backpacks {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Universal_Backpack", "solar_60th_uniform_ARC_Backpack", "solar_60th_uniform_Airborne_Backpack", "solar_60th_uniform_ARF_Backpack", "solar_60th_uniform_Customs_Dawn_Backpack"};
    };
    class solar_60th_uniform_NVGs {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_ARF_NVG", "solar_60th_uniform_ARC_NVG", "solar_60th_uniform_Misc_NVG"};
    };
    class solar_60th_uniform_Facewear_Visors {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_ARC_Facewear", "solar_60th_uniform_Misc_Facewear"};
    };
};

// ACE Arsenal Extended: the regular 60th entries on each arsenal tab, one category per role. Each <Role>\<Item>
// config points its classes at a button here (XtdGearInfos). Members' customs have their own "Custom ..." entries
// (Customs\config.cpp)
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Helmets {
            label = "Helmets";
            author = "Caleb";
            options[] = { "ARC", "ARF", "Airborne", "Reservist", "Pilot" };

            class ARC {
                label = "ARC";
                values[] = { "ARC_Base", "ARC_Medic", "ARC_Engineer" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARC_Base { label = "Base"; description = "ARC Helmet (Base)"; };
                class ARC_Medic { label = "Medic"; description = "ARC Helmet (Medic)"; };
                class ARC_Engineer { label = "Engineer"; description = "ARC Helmet (Engineer)"; };
            };
            class ARF {
                label = "ARF";
                values[] = { "ARF" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARF { label = "ARF"; description = "ARF Helmet"; };
            };
            class Airborne {
                label = "Airborne";
                values[] = { "Airborne", "Medic", "ABN_Engineer" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Airborne { label = "Airborne"; description = "Airborne Helmet (Base)"; };
                class Medic { label = "Medic"; description = "Airborne Helmet (Medic)"; };
                class ABN_Engineer { label = "Engineer"; description = "Airborne Helmet (Engineer)"; };
            };
            class Reservist {
                label = "Reservist";
                values[] = { "RES_Base", "RES_Medic", "RES_Engineer", "RES_NCO" };
                changeingame = 0;
                alwaysSelectable = 1;
                class RES_Base { label = "Base"; description = "Reservist Helmet (Base)"; };
                class RES_Medic { label = "Medic"; description = "Reservist Helmet (Medic)"; };
                class RES_Engineer { label = "Engineer"; description = "Reservist Helmet (Engineer)"; };
                class RES_NCO { label = "NCO"; description = "Reservist Helmet (NCO)"; };
            };
            class Pilot {
                label = "Pilot";
                values[] = { "PLT_Base" };
                changeingame = 0;
                alwaysSelectable = 1;
                class PLT_Base { label = "Base"; description = "Pilot Helmet (Base)"; };
            };
        };

        // The other helmets (BARC, Engineer, Tanker, Phase 1, Phase 2) in their own "Misc Helmets" entry
        class solar_60th_Helmets_Misc {
            label = "Misc Helmets";
            author = "Caleb";
            options[] = { "Helmet" };

            class Helmet {
                label = "Helmet";
                values[] = { "BARC", "Engineer", "Tanker", "Phase1", "Phase2" };
                changeingame = 0;
                alwaysSelectable = 1;
                class BARC { label = "BARC"; description = "BARC Helmet"; };
                class Engineer { label = "Engineer"; description = "Engineer Helmet"; };
                class Tanker { label = "Tanker"; description = "Tanker Helmet"; };
                class Phase1 { label = "Phase 1"; description = "Phase 1 Helmet"; };
                class Phase2 { label = "Phase 2"; description = "Phase 2 Helmet"; };
            };
        };

        class solar_60th_Uniforms {
            label = "Uniforms";
            author = "Caleb";
            options[] = { "ARC", "ARF", "Airborne", "Reservist", "Pilot" };

            class ARC {
                label = "ARC";
                values[] = { "ARC_Base", "ARC_Medic", "ARC_Engineer" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARC_Base { label = "Base"; description = "ARC Armour (Base)"; };
                class ARC_Medic { label = "Medic"; description = "ARC Armour (Medic)"; };
                class ARC_Engineer { label = "Engineer"; description = "ARC Armour (Engineer)"; };
            };
            class ARF {
                label = "ARF";
                values[] = { "ARF_Base" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARF_Base { label = "Base"; description = "ARF Armour (Base)"; };
            };
            class Airborne {
                label = "Airborne";
                values[] = { "ABN_Base", "ABN_Medic", "ABN_Engineer" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ABN_Base { label = "Base"; description = "Airborne Armour (Base)"; };
                class ABN_Medic { label = "Medic"; description = "Airborne Armour (Medic)"; };
                class ABN_Engineer { label = "Engineer"; description = "Airborne Armour (Engineer)"; };
            };
            class Reservist {
                label = "Reservist";
                values[] = { "RES_Base", "RES_Medic", "RES_Engineer", "RES_NCO" };
                changeingame = 0;
                alwaysSelectable = 1;
                class RES_Base { label = "Base"; description = "Reservist Armour (Base)"; };
                class RES_Medic { label = "Medic"; description = "Reservist Armour (Medic)"; };
                class RES_Engineer { label = "Engineer"; description = "Reservist Armour (Engineer)"; };
                class RES_NCO { label = "NCO"; description = "Reservist Armour (NCO)"; };
            };
            class Pilot {
                label = "Pilot";
                values[] = { "PLT_Base" };
                changeingame = 0;
                alwaysSelectable = 1;
                class PLT_Base { label = "Base"; description = "Pilot Armour (Base)"; };
            };
        };

        class solar_60th_Vests {
            label = "Vests";
            author = "Caleb";
            options[] = { "Universal", "Airborne", "ARC", "Command", "ARF", "Pilot" };

            class Universal {
                label = "Universal";
                values[] = { "SL", "Suspenders", "Vest1", "Pouches" };
                changeingame = 0;
                alwaysSelectable = 1;
                class SL         { label = "SL Vest";    description = "SL Vest, level 2"; };
                class Suspenders { label = "Suspenders"; description = "Suspenders, level 2"; };
                class Vest1      { label = "Vest 1";     description = "Vest 1, level 2"; };
                class Pouches    { label = "Pouches";    description = "Pouches, level 2"; };
            };
            class Airborne {
                label = "Airborne";
                values[] = { "SquadBag" };
                changeingame = 0;
                alwaysSelectable = 1;
                class SquadBag { label = "Squad Bag"; description = "Squad Bag, level 1"; };
            };
            class ARC {
                label = "ARC";
                values[] = { "Plating" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Plating { label = "ARC Vest"; description = "ARC Vest, level 3 (chest, body and arms). Has the wrist rocket"; };
            };
            class Command {
                label = "Command";
                values[] = { "Command" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Command { label = "Command Pauldron"; description = "Command Pauldron, level 2"; };
            };
            class ARF {
                label = "ARF";
                values[] = { "Kama", "Modular" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Kama    { label = "Kama";    description = "Kama, level 2, 30 lb"; };
                class Modular { label = "Modular"; description = "Modular Vest, level 2, 30 lb"; };
            };
            class Pilot {
                label = "Pilot";
                values[] = { "Harness" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Harness { label = "Pilot Harness"; description = "Pilot Harness, level 2"; };
            };
        };

        class solar_60th_NVGs {
            label = "NVG";
            author = "Caleb";
            options[] = { "ARF", "ARC", "Misc" };

            class ARF {
                label = "ARF";
                values[] = { "Chip" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Chip { label = "NVG Chip"; description = "Nothing on the helmet"; };
            };
            class ARC {
                label = "ARC";
                values[] = { "Rangefinder" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Rangefinder { label = "Rangefinder"; description = "Rangefinder"; };
            };
            class Misc {
                label = "Misc";
                values[] = { "P2Visor", "Heavy1", "Heavy2" };
                changeingame = 0;
                alwaysSelectable = 1;
                class P2Visor { label = "P2 NVG Visor"; description = "P2 NVG Visor"; };
                class Heavy1 { label = "Heavy Visor 1"; description = "Heavy Visor 1"; };
                class Heavy2 { label = "Heavy Visor 2"; description = "Heavy Visor 2"; };
            };
        };
    };

    class CfgVehicles {
        class solar_60th_Backpacks {
            label = "Clone Backpacks";
            author = "Caleb";
            options[] = { "Universal", "Jetpacks", "ARC", "ARF" };

            class Universal {
                label = "Universal";
                values[] = { "Engineer", "CT", "CT_LR", "Base" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Engineer { label = "Engineer Backpack"; description = "Engineer Backpack, long-range radio, 200 lb capacity"; };
                class CT { label = "CT Backpack"; description = "CT Backpack, 50 lb capacity"; };
                class CT_LR { label = "CT LR Backpack"; description = "CT Backpack, long-range radio, 50 lb capacity"; };
                class Base { label = "Base Backpack"; description = "Base Backpack, 50 lb capacity"; };
            };

            class Jetpacks {
                label = "Jetpacks";
                values[] = { "JT12", "JT12_Cadet", "JT12_BPR", "JT12_Engineer", "Dawn" };
                changeingame = 0;
                alwaysSelectable = 1;
                class JT12 { label = "JT-12 (Billeted)"; description = "Jetpack, full member"; };
                class JT12_Cadet { label = "JT-12 (Cadet)"; description = "Jetpack, cadet"; };
                class JT12_BPR { label = "JT-12 (BPR)"; description = "Jetpack, BPR backpack rocket"; };
                class JT12_Engineer { label = "JT-12 (Engineer)"; description = "Jetpack, 200 lb capacity"; };
                class Dawn { label = "Dawn"; description = "Dawn's Jetpack"; };
            };
            class ARC {
                label = "ARC";
                values[] = { "ARC" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARC { label = "ARC Backpack"; description = "ARC Backpack, long-range radio, 50 lb capacity"; };
            };
            class ARF {
                label = "ARF";
                values[] = { "MiniLR", "ARF_LR", "JT12_ARF" };
                changeingame = 0;
                alwaysSelectable = 1;
                class MiniLR { label = "Mini LR"; description = "Mini LR, long-range radio, 150 lb capacity"; };
                class ARF_LR { label = "ARF LR"; description = "ARF LR, long-range radio, 150 lb capacity"; };
                class JT12_ARF { label = "JT-12 (ARF)"; description = "Jetpack, long-range radio, 150 lb capacity"; };
            };
        };
    };

    class CfgGlasses {
        class solar_60th_Facewear_Visors {
            label = "Facewear";
            author = "Caleb";
            options[] = { "ARC", "ARF", "Misc" };

            class ARC {
                label = "ARC";
                values[] = { "CC1", "CC2", "Rangefinder" };
                changeingame = 0;
                alwaysSelectable = 1;
                class CC1 { label = "Commander 1"; description = "Commander Visor 1"; };
                class CC2 { label = "Commander 2"; description = "Commander Visor 2"; };
                class Rangefinder { label = "Rangefinder"; description = "Rangefinder, look only"; };
            };
            class ARF {
                label = "ARF";
                values[] = { "ARF_Flap" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARF_Flap { label = "ARF Flap"; description = "ARF Flap"; };
            };
            class Misc {
                label = "Misc";
                values[] = { "P1", "P1_Flipped" };
                changeingame = 0;
                alwaysSelectable = 1;
                class P1 { label = "P1 Visor"; description = "P1 Visor, down"; };
                class P1_Flipped { label = "P1 Visor (Flipped)"; description = "P1 Visor, flipped up"; };
            };
        };
    };
};
