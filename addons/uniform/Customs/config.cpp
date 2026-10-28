class CfgPatches {
    class solar_60th_uniform_Customs {
        units[] = {
            "solar_60th_Unit_Airborne_Dawn", "solar_60th_Unit_ARC_Violet", "solar_60th_Unit_ARC_Waffle", "solar_60th_Unit_ARC_Nik", "solar_60th_Unit_ARC_Atticus",
            "solar_60th_Unit_ARC_Vash", "solar_60th_Unit_B1_Rodeo", "solar_60th_Unit_Airborne_Caleb","solar_60th_Backpack_Engineer_Atticus"
        };
        weapons[] = {
            "solar_60th_Helmet_Airborne_Dawn", "solar_60th_Helmet_Airborne_Cake", "solar_60th_Helmet_ARC_Atlas", "solar_60th_Helmet_ARC_Violet", "solar_60th_Helmet_ARC_Waffle", "solar_60th_Helmet_ARC_Nik", "solar_60th_Helmet_ARC_Atticus", "solar_60th_Helmet_ARC_Vash", "solar_60th_Helmet_B1_Rodeo",
            "solar_60th_Uniform_Airborne_Dawn", "solar_60th_Uniform_ARC_Violet", "solar_60th_Uniform_ARC_Waffle", "solar_60th_Uniform_ARC_Nik", "solar_60th_Uniform_ARC_Atticus",
            "solar_60th_Uniform_ARC_Vash", "solar_60th_Uniform_B1_Rodeo", "solar_60th_Uniform_Airborne_Caleb","solar_60th_Vest_ARC_Atticus"
        };
        requiredVersion = 2.0;
        requiredAddons[] = {
            "solar_60th_uniform_Headgear_ARC", "solar_60th_uniform_Headgear_Airborne", "solar_60th_uniform_Headgear_Phase2",
            "solar_60th_uniform_Uniforms_ARC", "solar_60th_uniform_Uniforms_Airborne", "solar_60th_uniform_Vests", "solar_60th_uniform_Backpacks",
            "ls_characters_droid" // Legion Studios B1 (Rodeo)
        };
    };
};

// Members' custom helmets, armour, vests and backpacks, all in one place. Class names keep their old ARC/Airborne names so saved
// loadouts keep working. In the arsenal, Dawn's sit under Airborne, Atlas's under ARC and the rest under Customs.
// Dawn's jetpack stays with the other jetpacks (Backpacks). Rodeo's B1 sits under its own Droids category

// The uniform item for a unit class below
#define CUSTOM_UNIFORM_INFO(UNIT) \
    class ItemInfo: ItemInfo { \
        uniformModel = "-"; \
        uniformClass = UNIT; \
        uniformType = "Neopren"; \
        containerClass = "Supply200"; \
        mass = 15; \
    }

class CfgVehicles {
    // 60th units (Uniforms\ARC and Uniforms\Airborne)
    class solar_60th_Unit_ARC;
    class solar_60th_Unit_Airborne;
    // 60th backpacks (Backpacks)
    class solar_60th_Backpack_Engineer;
    // Legion Studios
    class ls_droid_b1;

    // Dawn Custom
    class solar_60th_Unit_Airborne_Dawn: solar_60th_Unit_Airborne {
        displayName = "[60th] Clone (Dawn)";
        uniformClass = "solar_60th_Uniform_Airborne_Dawn";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_dawn_co.paa", // Upper
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_dawn_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2\Phase2ArmorUndersuit_co.paa" // Undersuit
        };
    };

    // Caleb Custom
    class solar_60th_Unit_Airborne_Caleb: solar_60th_Unit_Airborne {
        displayName = "[60th] Clone (Caleb)";
        uniformClass = "solar_60th_Uniform_Airborne_Caleb";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_caleb_co.paa", // Upper
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_caleb_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2\Phase2ArmorUndersuit_co.paa" // Undersuit
        };
    };

    // Violet Custom
    class solar_60th_Unit_ARC_Violet: solar_60th_Unit_ARC {
        displayName = "[60th] Clone (Violet)";
        uniformClass = "solar_60th_Uniform_ARC_Violet";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_violet_co.paa", // Upper
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_violet_co.paa", // Lower
            "\z\wps\addons\uniforms\data\arc\Phase2ARCArmorUndersuit_co.paa" // Undersuit
        };
    };

    // Waffle Custom
    class solar_60th_Unit_ARC_Waffle: solar_60th_Unit_ARC {
        displayName = "[60th] Clone (Waffle)";
        uniformClass = "solar_60th_Uniform_ARC_Waffle";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_waffle_co.paa", // Upper
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_waffle_co.paa", // Lower
            "\z\wps\addons\uniforms\data\arc\Phase2ARCArmorUndersuit_co.paa" // Undersuit
        };
    };

    // Nik Custom
    class solar_60th_Unit_ARC_Nik: solar_60th_Unit_ARC {
        displayName = "[60th] Clone (Nik)";
        uniformClass = "solar_60th_Uniform_ARC_Nik";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_nik_co.paa", // Upper
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_nik_co.paa", // Lower
            "\z\wps\addons\uniforms\data\arc\Phase2ARCArmorUndersuit_co.paa" // Undersuit
        };
    };

    // Atticus Custom
    class solar_60th_Unit_ARC_Atticus: solar_60th_Unit_ARC {
        displayName = "[60th] Clone (Atticus)";
        uniformClass = "solar_60th_Uniform_ARC_Atticus";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_atticus_co.paa", // Upper
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_atticus_co.paa", // Lower
            "\z\wps\addons\uniforms\data\arc\Phase2ARCArmorUndersuit_co.paa" // Undersuit
        };
    };

    // Vash Custom
    class solar_60th_Unit_ARC_Vash: solar_60th_Unit_ARC {
        displayName = "[60th] Clone (Vash)";
        uniformClass = "solar_60th_Uniform_ARC_Vash";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_vash_co.paa", // Upper
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_vash_co.paa", // Lower
            "\z\wps\addons\uniforms\data\arc\Phase2ARCArmorUndersuit_co.paa" // Undersuit
        };
    };

    // Rodeo Custom: Legion Studios' B1 body in Rodeo's textures. The head is its own helmet (CfgWeapons below), the
    // backpack stays LS's. Hidden from Eden and Zeus, worn through the uniform below.
    // LS droids are OPFOR models (modelSides 0, 3), so every side is allowed here or BLUFOR players couldn't wear it
    class solar_60th_Unit_B1_Rodeo: ls_droid_b1 {
        scope = 1;
        scopeCurator = 1;
        author = "Caleb";
        displayName = "[60th] B1 Battle Droid (Rodeo)";
        uniformClass = "solar_60th_Uniform_B1_Rodeo";
        modelSides[] = {0, 1, 2, 3};
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60th_b1_upper_rodeo_co.paa", // Upper
            "\z\solar_60th\addons\uniform\data\60th_b1_lower_rodeo_co.paa" // Lower
        };
    };

    // Backpacks
    // Atticus Custom: the Engineer Backpack (same capacity and radio) in Atticus's textures
    class solar_60th_Backpack_Engineer_Atticus: solar_60th_Backpack_Engineer {
        displayName = "[60th] Engineer Backpack (Atticus)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60th_backpack_atticus_co.paa", // Pack
            "\z\solar_60th\addons\uniform\data\60th_backpack_accessories_atticus_co.paa" // Pouches and attachments
        };
    };
};

class CfgWeapons {
    // 60th helmets (Headgear\ARC, Headgear\Airborne and Headgear\Phase2)
    class solar_60th_Helmet_ARC;
    class solar_60th_Helmet_Airborne;
    class solar_60th_Helmet_Phase2;

    // 60th armour (Uniforms\ARC and Uniforms\Airborne)
    class wps_uniforms_uniform_ARC;
    class wps_uniforms_uniform_P2;
    class solar_60th_Uniform_ARC: wps_uniforms_uniform_ARC {
        class ItemInfo;
    };
    class solar_60th_Uniform_Airborne: wps_uniforms_uniform_P2 {
        class ItemInfo;
    };

    // 60th vests (Vests)
    class solar_60th_Vest_ARC;

    // Legion Studios
    class ls_droidHelmet_b1;
    class ls_droidUniform_base;
    class ls_droidUniform_b1: ls_droidUniform_base {
        class ItemInfo;
    };

    // Helmets
    // Dawn's: the 60th Phase 2 helmet (HUD and helmet cam) in Dawn's texture, plus the Airborne extras
    class solar_60th_Helmet_Airborne_Dawn: solar_60th_Helmet_Phase2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Dawn)";
        solar_60th_hud_notify[] = {"airborne"}; // HUD Notifications panel rows: airborne condition set on the Squad Lead Panel
        solar_60th_slPanel = 1; // Squad Lead Panel (equipment\SquadLead)
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_phase2_dawn_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };

    // Cake Custom
    class solar_60th_Helmet_Airborne_Cake: solar_60th_Helmet_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Cake)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_abn_cake_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };

    // Atlas Custom
    class solar_60th_Helmet_ARC_Atlas: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Atlas)";
        solar_60th_slPanel = 1; // Squad Lead Panel (equipment\SquadLead)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_helmet_arc_atlas_co.paa", 
            "\z\wps\addons\helmets\data\arc\ARCLight_co.paa", 
            "#(argb,8,8,3)color(1,0.349,0,1,co)"
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ARC.rvmat",
            "\z\solar_60th\addons\uniform\data\thermal\ARCLight.rvmat",
            "\z\solar_60th\addons\uniform\data\60_visor_orange_atlas.rvmat"
        };
    };

    // Violet Custom
    class solar_60th_Helmet_ARC_Violet: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Violet)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_arc_violet_co.paa", "\z\wps\addons\helmets\data\arc\ARCLight_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };

    // Waffle Custom
    class solar_60th_Helmet_ARC_Waffle: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Waffle)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_arc_waffle_co.paa", "\z\wps\addons\helmets\data\arc\ARCLight_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };

    // Nik Custom
    class solar_60th_Helmet_ARC_Nik: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Nik)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_arc_nik_co.paa", "\z\wps\addons\helmets\data\arc\ARCLight_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };

    // Atticus Custom
    class solar_60th_Helmet_ARC_Atticus: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Atticus)";
        solar_60th_mineDetector = 1; // Mine Detector HUD (equipment\Engineering\Detector)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60th_helmet_arc_atticus_co.paa",
            "\z\wps\addons\helmets\data\arc\ARCLight_co.paa",
            "#(argb,8,8,3)color(0.20784314,0.023529412,0.011764706,1,co)"
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ARC.rvmat",
            "\z\solar_60th\addons\uniform\data\thermal\ARCLight.rvmat",
            "\z\solar_60th\addons\uniform\data\60_visor_red_atticus.rvmat"
        };
    };

    // Vash Custom
    class solar_60th_Helmet_ARC_Vash: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Vash)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_arc_vash_co.paa", "\z\wps\addons\helmets\data\arc\ARCLight_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };

    // Rodeo Custom: Legion Studios' B1 head. LS paints it from the body's upper texture, so it uses Rodeo's upper
    class solar_60th_Helmet_B1_Rodeo: ls_droidHelmet_b1 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] B1 Droid Head (Rodeo)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60th_b1_upper_rodeo_co.paa"};
    };

    // Armour   
    class solar_60th_Uniform_Airborne_Dawn: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Dawn)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_Airborne_Dawn");
    };

    // Caleb Custom
    class solar_60th_Uniform_Airborne_Caleb: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Caleb)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_Airborne_Caleb");
    };

    // Violet Custom
    class solar_60th_Uniform_ARC_Violet: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 ARC Armour (Violet)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_ARC_Violet");
    };

    // Waffle Custom
    class solar_60th_Uniform_ARC_Waffle: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 ARC Armour (Waffle)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_ARC_Waffle");
    };

    // Nik Custom
    class solar_60th_Uniform_ARC_Nik: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 ARC Armour (Nik)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_ARC_Nik");
    };

    // Atticus Custom
    class solar_60th_Uniform_ARC_Atticus: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 ARC Armour (Atticus)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_ARC_Atticus");
    };

    // Vash Custom
    class solar_60th_Uniform_ARC_Vash: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 ARC Armour (Vash)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_ARC_Vash");
    };

    // Rodeo Custom: keeps LS's B1 uniform item (container, weight, picture), with Rodeo's textures on the ground model
    class solar_60th_Uniform_B1_Rodeo: ls_droidUniform_b1 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] B1 Battle Droid (Rodeo)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60th_b1_upper_rodeo_co.paa",
            "\z\solar_60th\addons\uniform\data\60th_b1_lower_rodeo_co.paa"
        };
        class ItemInfo: ItemInfo {
            uniformClass = "solar_60th_Unit_B1_Rodeo";
        };
    };

    // Vests
    // Atticus Custom: the ARC Vest (same protection, keeps the wrist rocket) in Atticus's textures
    class solar_60th_Vest_ARC_Atticus: solar_60th_Vest_ARC {
        displayName = "[60th] ARC Vest (Atticus)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60th_arc_attachment__2_atticus_co.paa", // Top
            "\z\solar_60th\addons\uniform\data\60th_arc_attachment__1_atticus_co.paa" // Bottom
        };
    };
};

// ACE Arsenal Extended: the "Helmets", "Uniforms", "Vests" and "Clone Backpacks" entries (Headgear\config.cpp,
// Uniforms\config.cpp, Vests\config.cpp, Backpacks\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Airborne_Dawn { model = "solar_60th_Helmets"; Airborne = "Dawn"; };
        class solar_60th_Helmet_Airborne_Cake { model = "solar_60th_Helmets"; Customs = "Cake"; };
        class solar_60th_Helmet_ARC_Atlas     { model = "solar_60th_Helmets"; ARC = "ARC_Atlas"; };
        class solar_60th_Helmet_ARC_Violet    { model = "solar_60th_Helmets"; Customs = "Violet"; };
        class solar_60th_Helmet_ARC_Waffle    { model = "solar_60th_Helmets"; Customs = "Waffle"; };
        class solar_60th_Helmet_ARC_Nik       { model = "solar_60th_Helmets"; Customs = "Nik"; };
        class solar_60th_Helmet_ARC_Atticus   { model = "solar_60th_Helmets"; Customs = "Atticus"; };
        class solar_60th_Helmet_ARC_Vash      { model = "solar_60th_Helmets"; Customs = "Vash"; };
        class solar_60th_Helmet_B1_Rodeo      { model = "solar_60th_Helmets"; Droids = "B1_Rodeo"; };

        class solar_60th_Uniform_Airborne_Dawn { model = "solar_60th_Uniforms"; Airborne = "ABN_Dawn"; };
        class solar_60th_Uniform_ARC_Violet    { model = "solar_60th_Uniforms"; Customs = "Violet"; };
        class solar_60th_Uniform_ARC_Waffle    { model = "solar_60th_Uniforms"; Customs = "Waffle"; };
        class solar_60th_Uniform_ARC_Nik       { model = "solar_60th_Uniforms"; Customs = "Nik"; };
        class solar_60th_Uniform_ARC_Atticus   { model = "solar_60th_Uniforms"; Customs = "Atticus"; };
        class solar_60th_Uniform_ARC_Vash      { model = "solar_60th_Uniforms"; Customs = "Vash"; };
        class solar_60th_Uniform_Airborne_Caleb { model = "solar_60th_Uniforms"; Customs = "Caleb"; };
        class solar_60th_Uniform_B1_Rodeo      { model = "solar_60th_Uniforms"; Droids = "B1_Rodeo"; };

        class solar_60th_Vest_ARC_Atticus { model = "solar_60th_Vests"; ARC = "Atticus"; };
    };
    class CfgVehicles {
        class solar_60th_Backpack_Engineer_Atticus { model = "solar_60th_Backpacks"; Misc = "Engineer_Atticus"; };
    };
};
