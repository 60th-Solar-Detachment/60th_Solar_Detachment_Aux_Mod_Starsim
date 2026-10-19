class CfgPatches {
    class solar_60th_uniform_Customs {
        units[] = {"solar_60th_Unit_Airborne_Dawn", "solar_60th_Unit_ARC_Violet", "solar_60th_Unit_ARC_Waffle", "solar_60th_Unit_ARC_Nik"};
        weapons[] = {
            "solar_60th_Helmet_Airborne_Dawn", "solar_60th_Helmet_Airborne_Cake", "solar_60th_Helmet_ARC_Atlas", "solar_60th_Helmet_ARC_Violet", "solar_60th_Helmet_ARC_Waffle", "solar_60th_Helmet_ARC_Nik", "solar_60th_Helmet_ARC_Atticus",
            "solar_60th_Uniform_Airborne_Dawn", "solar_60th_Uniform_ARC_Violet", "solar_60th_Uniform_ARC_Waffle", "solar_60th_Uniform_ARC_Nik"
        };
        requiredVersion = 2.0;
        requiredAddons[] = {
            "solar_60th_uniform_Headgear_ARC", "solar_60th_uniform_Headgear_Airborne", "solar_60th_uniform_Headgear_Phase2",
            "solar_60th_uniform_Uniforms_ARC", "solar_60th_uniform_Uniforms_Airborne"
        };
    };
};

// Members' custom helmets and armour, all in one place. Class names keep their old ARC/Airborne names so saved
// loadouts keep working. In the arsenal, Dawn's sit under Airborne, Atlas's under ARC and the rest under Customs.
// Dawn's jetpack stays with the other jetpacks (Backpacks)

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
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_helmet_arc_atlas_co.paa", 
            "\z\wps\addons\helmets\data\arc\ARCLight_co.paa", 
            "#(argb,8,8,3)color(1,0.349,0,1,co)"
        };
        hiddenSelectionsMaterials[] = {
            "\z\wps\addons\helmets\data\arc\Phase2ARC.rvmat",
            "\z\wps\addons\helmets\data\arc\ARCLight.rvmat",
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
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60th_helmet_arc_atticus_co.paa",
            "\z\wps\addons\helmets\data\arc\ARCLight_co.paa",
            "#(argb,8,8,3)color(0.20784314,0.023529412,0.011764706,1,co)"
        };
        hiddenSelectionsMaterials[] = {
            "\z\wps\addons\helmets\data\arc\Phase2ARC.rvmat",
            "\z\wps\addons\helmets\data\arc\ARCLight.rvmat",
            "\z\solar_60th\addons\uniform\data\60_visor_red_atticus.rvmat"
        };
    };

    // Armour   
    class solar_60th_Uniform_Airborne_Dawn: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Dawn)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_Airborne_Dawn");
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
};

// ACE Arsenal Extended: the "Helmets" and "Uniforms" entries (Headgear\config.cpp, Uniforms\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Airborne_Dawn { model = "solar_60th_Helmets"; Airborne = "Dawn"; };
        class solar_60th_Helmet_Airborne_Cake { model = "solar_60th_Helmets"; Customs = "Cake"; };
        class solar_60th_Helmet_ARC_Atlas     { model = "solar_60th_Helmets"; ARC = "ARC_Atlas"; };
        class solar_60th_Helmet_ARC_Violet    { model = "solar_60th_Helmets"; Customs = "Violet"; };
        class solar_60th_Helmet_ARC_Waffle    { model = "solar_60th_Helmets"; Customs = "Waffle"; };
        class solar_60th_Helmet_ARC_Nik       { model = "solar_60th_Helmets"; Customs = "Nik"; };
        class solar_60th_Helmet_ARC_Atticus   { model = "solar_60th_Helmets"; Customs = "Atticus"; };

        class solar_60th_Uniform_Airborne_Dawn { model = "solar_60th_Uniforms"; Airborne = "ABN_Dawn"; };
        class solar_60th_Uniform_ARC_Violet    { model = "solar_60th_Uniforms"; Customs = "Violet"; };
        class solar_60th_Uniform_ARC_Waffle    { model = "solar_60th_Uniforms"; Customs = "Waffle"; };
        class solar_60th_Uniform_ARC_Nik       { model = "solar_60th_Uniforms"; Customs = "Nik"; };
    };
};
