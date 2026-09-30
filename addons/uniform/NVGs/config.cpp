class CfgPatches {
    class solar_60th_uniform_NVGs {
        units[] = {};
        weapons[] = {
            "solar_60th_NVG_Rangefinder",
            "solar_60th_NVG_Specialist",
            "solar_60th_NVG_Specialist_AC",
            "solar_60th_NVG_Macro",
            "solar_60th_NVG_Macro_Flipped",
            "solar_60th_lamp_left",
            "solar_60th_lamp_double",
            "solar_60th_lamp_right",
            "solar_60th_p2_visor",
            "solar_60th_ARC_visor",
            "solar_60th_NVG_MedScanner"
        };
        requiredVersion = 2.0;
        requiredAddons[] = {"ls_characters_clone", "ls_characters_clone_legacy", "Indecisive_Armoury_units", "ls_activecamo"};
    };
};

class CfgWeapons {
    // Legion Studios
    class ls_cloneNVG_phase2_rangefinder;
    class lsd_gar_arfAntenna_nvg;
    class IDA_Clone_NVG;
    class IDA_Clone_NVG_flipped;
    class ls_cloneNVG_phase2Headlamp;
    class ls_cloneNVG_phase2Headlamp_double;
    class ls_cloneNVG_phase2Headlamp_right;
    class ls_cloneNVG_phase2_visor;
    class lsd_gar_p2Commander_nvg;
    class lsd_gar_medicalScanner_nvg;

    class solar_60th_NVG_Rangefinder: ls_cloneNVG_phase2_rangefinder {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Rangefinder";
        visionMode[] = {"Normal", "NVG", "TI"};
        thermalMode[] = {0}; // white hot only
    };

    class solar_60th_NVG_Specialist: lsd_gar_arfAntenna_nvg {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] ARF Antenna";
        visionMode[] = {"Normal", "NVG", "TI"};
        thermalMode[] = {0}; // white hot only
        ls_activeCamo_camoItem = "solar_60th_NVG_Specialist_AC"; // LS active camo version
    };

    // Active Camo version: blank texture + LS's active camo material. Scope 1 keeps it out of the arsenal
    class solar_60th_NVG_Specialist_AC: solar_60th_NVG_Specialist {
        scope = 1;
        scopeArsenal = 0;
        hiddenSelectionsTextures[] = {"\ls\core\addons\data\textures\blank_ca.paa"}; // camo1
        hiddenSelectionsMaterials[] = {"\ls\core\addons\data\materials\activeCamo.rvmat"}; // camo1
    };

    class solar_60th_NVG_Macro: IDA_Clone_NVG {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Macrobinocular";
        visionMode[] = {"Normal", "NVG", "TI"};
        thermalMode[] = {0}; // white hot only
    };

    class solar_60th_NVG_Macro_Flipped: IDA_Clone_NVG_flipped {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Macrobinocular (Flipped)";
        visionMode[] = {"Normal", "NVG", "TI"};
        thermalMode[] = {0}; // white hot only
    };

    class solar_60th_lamp_left: ls_cloneNVG_phase2Headlamp {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Headlamp (Left)";
    };

    class solar_60th_lamp_double: ls_cloneNVG_phase2Headlamp_double {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Headlamp (Double)";
    };

    class solar_60th_lamp_right: ls_cloneNVG_phase2Headlamp_right {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Headlamp (Right)";
    };

    class solar_60th_p2_visor: ls_cloneNVG_phase2_visor {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] P2 Visor";
        visionMode[] = {"Normal", "NVG", "TI"};
        thermalMode[] = {0}; // white hot only
    };

    class solar_60th_ARC_visor: lsd_gar_p2Commander_nvg {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] ARC Visor";
        visionMode[] = {"Normal", "NVG", "TI"};
        thermalMode[] = {0}; // white hot only
    };

    // Shows the squad medical HUD while worn (equipment\Medical\Scanner). Customs inheriting from it get the HUD too
    class solar_60th_NVG_MedScanner: lsd_gar_medicalScanner_nvg {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Med Scanner";
        visionMode[] = {"Normal", "NVG", "TI"};
        thermalMode[] = {0}; // white hot only
        solar_60th_medScanner = 1;
    };

};

// ACE Arsenal Extended: collapses every NVG into one "NVG" entry
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_NVGs {
            label = "NVG";
            author = "Caleb";
            options[] = { "P2", "ARC", "Airborne", "ARF", "Headlamp", "Medical" };

            class P2 {
                label = "P2";
                values[] = { "Visor" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Visor { label = "P2 Visor"; description = "P2 Visor"; };
            };

            class ARC {
                label = "ARC";
                values[] = { "Visor", "Rangefinder" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Visor { label = "ARC Visor"; description = "ARC Visor"; };
                class Rangefinder { label = "Rangefinder"; description = "Rangefinder"; };
            };

            class Airborne {
                label = "Airborne";
                values[] = { "Macro", "Macro_Flipped" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Macro { label = "Macrobinocular"; description = "Macrobinocular"; };
                class Macro_Flipped { label = "Macrobinocular (Flipped)"; description = "Macrobinocular (Flipped)"; };
            };

            class ARF {
                label = "ARF";
                values[] = { "Specialist" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Specialist { label = "ARF Antenna"; description = "ARF Antenna"; };
            };

            class Headlamp {
                label = "Headlamp";
                values[] = { "Left", "Double", "Right" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Left { label = "Headlamp (Left)"; description = "Headlamp (Left)"; };
                class Double { label = "Headlamp (Double)"; description = "Headlamp (Double)"; };
                class Right { label = "Headlamp (Right)"; description = "Headlamp (Right)"; };
            };

            class Medical {
                label = "Medical";
                values[] = { "MedScanner" };
                changeingame = 0;
                alwaysSelectable = 1;
                class MedScanner { label = "Med Scanner"; description = "Squad medical HUD, white hot thermals"; };
            };
        };
    };
};


class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_NVG_Rangefinder { model = "solar_60th_NVGs"; ARC = "Rangefinder"; };
        class solar_60th_ARC_visor { model = "solar_60th_NVGs"; ARC = "Visor"; };
        class solar_60th_NVG_Specialist { model = "solar_60th_NVGs"; ARF = "Specialist"; };
        class solar_60th_NVG_Macro { model = "solar_60th_NVGs"; Airborne = "Macro"; };
        class solar_60th_NVG_Macro_Flipped { model = "solar_60th_NVGs"; Airborne = "Macro_Flipped"; };
        class solar_60th_lamp_left { model = "solar_60th_NVGs"; Headlamp = "Left"; };
        class solar_60th_lamp_double { model = "solar_60th_NVGs"; Headlamp = "Double"; };
        class solar_60th_lamp_right { model = "solar_60th_NVGs"; Headlamp = "Right"; };
        class solar_60th_p2_visor { model = "solar_60th_NVGs"; P2 = "Visor"; };
        class solar_60th_NVG_MedScanner { model = "solar_60th_NVGs"; Medical = "MedScanner"; };
    };
};
