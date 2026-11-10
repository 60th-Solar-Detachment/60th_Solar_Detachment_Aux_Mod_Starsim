#include "..\script_customs.hpp"

class CfgPatches {
    class solar_60th_uniform_Customs_Atticus {
        units[] = {"solar_60th_Unit_ARC_Atticus", "solar_60th_Backpack_Engineer_Atticus"};
        weapons[] = {"solar_60th_Helmet_ARC_Atticus", "solar_60th_Uniform_ARC_Atticus", "solar_60th_Vest_ARC_Atticus", "solar_60th_NVG_HeavyVisor3_Atticus"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Headgear_ARC", "solar_60th_uniform_Uniforms_ARC", "solar_60th_uniform_Vests", "solar_60th_uniform_Backpacks", "wps_attachments"};
    };
};

// Atticus: ARC armour, helmet (with the Mine Detector), ARC Vest, Engineer Backpack and Heavy Visor 3
class CfgVehicles {
    // 60th (Uniforms\ARC, Backpacks)
    class solar_60th_Unit_ARC;
    class solar_60th_Backpack_Engineer;

    class solar_60th_Unit_ARC_Atticus: solar_60th_Unit_ARC {
        displayName = "[60th] Clone (Atticus)";
        uniformClass = "solar_60th_Uniform_ARC_Atticus";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Atticus\data\60th_uniform_upper_atticus_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Customs\Atticus\data\60th_uniform_lower_atticus_co.paa", // Lower
            "\z\wps\addons\uniforms\data\arc\Phase2ARCArmorUndersuit_co.paa" // Undersuit
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_upper_arc.rvmat", // Upper
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_lower_arc.rvmat", // Lower
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ARCArmorUndersuit.rvmat" // Undersuit
        };
    };

    // The Engineer Backpack (same capacity and radio) in Atticus's textures
    class solar_60th_Backpack_Engineer_Atticus: solar_60th_Backpack_Engineer {
        displayName = "[60th] Engineer Backpack (Atticus)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Atticus\data\60th_backpack_atticus_co.paa", // Pack
            "\z\solar_60th\addons\uniform\Customs\Atticus\data\60th_backpack_accessories_atticus_co.paa" // Pouches and attachments
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_backpack_engineer.rvmat", // Pack
            "\z\wps\addons\backpacks\data\engi\VoidBackpackBags.rvmat" // Pouches and attachments (WPS's)
        };
    };
};

class CfgWeapons {
    // 60th (Headgear\ARC, Uniforms\ARC, Vests)
    class solar_60th_Helmet_ARC;
    class wps_uniforms_uniform_ARC;
    class solar_60th_Uniform_ARC: wps_uniforms_uniform_ARC {
        class ItemInfo;
    };
    class solar_60th_Vest_ARC;
    // Wolfpack Studios
    class wps_attachments_nvg_commandvisor_3;

    class solar_60th_Helmet_ARC_Atticus: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Atticus)";
        solar_60th_mineDetector = 1; // Mine Detector HUD (equipment\Engineering\Detector)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Atticus\data\60th_helmet_arc_atticus_co.paa",
            "\z\wps\addons\helmets\data\arc\ARCLight_co.paa",
            "#(argb,8,8,3)color(0.20784314,0.023529412,0.011764706,1,co)"
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_arc.rvmat",
            "\z\solar_60th\addons\uniform\data\thermal\ARCLight.rvmat",
            "\z\solar_60th\addons\uniform\Customs\Atticus\data\60th_visor_red_atticus.rvmat"
        };
    };
    class solar_60th_Uniform_ARC_Atticus: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 ARC Armour (Atticus)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_ARC_Atticus");
    };
    // The ARC Vest (same protection, keeps the wrist rocket) in Atticus's textures
    class solar_60th_Vest_ARC_Atticus: solar_60th_Vest_ARC {
        displayName = "[60th] ARC Vest (Atticus)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Atticus\data\60th_arc_attachment_2_atticus_co.paa", // Top
            "\z\solar_60th\addons\uniform\Customs\Atticus\data\60th_arc_attachment_1_atticus_co.paa" // Bottom
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_vest_arc_top.rvmat", // Top
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_vest_arc_bottom.rvmat" // Bottom
        };
    };
    // WPS's Command Visor 3 in Atticus's texture, with night vision and thermal like the other 60th NVGs
    class solar_60th_NVG_HeavyVisor3_Atticus: wps_attachments_nvg_commandvisor_3 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Heavy Visor 3 (Atticus)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\Customs\Atticus\data\60th_nvg_atticus_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_nvg_ccvisor3.rvmat"};
        modelOptics = "";
        ace_nightvision_border = "";
        visionMode[] = {"Normal", "NVG", "TI"};
        thermalMode[] = {0};
    };
};

// ACE Arsenal Extended: Customs in "Helmets" and "Uniforms", ARC in "Vests" and "NVG", Misc in "Clone Backpacks"
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_ARC_Atticus  { model = "solar_60th_Helmets"; Customs = "Atticus"; };
        class solar_60th_Uniform_ARC_Atticus { model = "solar_60th_Uniforms"; Customs = "Atticus"; };
        class solar_60th_Vest_ARC_Atticus    { model = "solar_60th_Vests"; ARC = "Atticus"; };
        class solar_60th_NVG_HeavyVisor3_Atticus { model = "solar_60th_NVGs"; ARC = "Heavy3_Atticus"; };
    };
    class CfgVehicles {
        class solar_60th_Backpack_Engineer_Atticus { model = "solar_60th_Backpacks"; Misc = "Engineer_Atticus"; };
    };
};
