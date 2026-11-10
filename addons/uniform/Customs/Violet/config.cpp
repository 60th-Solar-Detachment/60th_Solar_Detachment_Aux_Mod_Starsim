#include "..\script_customs.hpp"

class CfgPatches {
    class solar_60th_uniform_Customs_Violet {
        units[] = {"solar_60th_Unit_ARC_Violet"};
        weapons[] = {"solar_60th_Helmet_ARC_Violet", "solar_60th_Uniform_ARC_Violet", "solar_60th_Vest_ARC_Violet"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Headgear_ARC", "solar_60th_uniform_Uniforms_ARC", "solar_60th_uniform_Vests"};
    };
};

// Violet: ARC armour, helmet and ARC Vest
class CfgVehicles {
    // 60th (Uniforms\ARC)
    class solar_60th_Unit_ARC;

    class solar_60th_Unit_ARC_Violet: solar_60th_Unit_ARC {
        displayName = "[60th] Clone (Violet)";
        uniformClass = "solar_60th_Uniform_ARC_Violet";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Violet\data\60th_uniform_upper_violet_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Customs\Violet\data\60th_uniform_lower_violet_co.paa", // Lower
            "\z\wps\addons\uniforms\data\arc\Phase2ARCArmorUndersuit_co.paa" // Undersuit
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_upper_arc.rvmat", // Upper
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_lower_arc.rvmat", // Lower
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ARCArmorUndersuit.rvmat" // Undersuit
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

    class solar_60th_Helmet_ARC_Violet: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Violet)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Violet\data\60th_helmet_arc_violet_co.paa", // Helmet
            "\z\wps\addons\helmets\data\arc\ARCLight_co.paa", // Light
            "#(argb,8,8,3)color(0.25882354,0.074509807,0.44313726,1,co)" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_arc.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\ARCLight.rvmat", // Light
            "\z\solar_60th\addons\uniform\Customs\Violet\data\60th_visor_purple_violet.rvmat" // Visor
        };
    };
    class solar_60th_Uniform_ARC_Violet: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 ARC Armour (Violet)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_ARC_Violet");
    };
    // The ARC Vest (same protection, keeps the wrist rocket) in Violet's textures
    class solar_60th_Vest_ARC_Violet: solar_60th_Vest_ARC {
        displayName = "[60th] ARC Vest (Violet)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Violet\data\60th_arc_attachment_2_violet_co.paa", // Top
            "\z\solar_60th\addons\uniform\Customs\Violet\data\60th_arc_attachment_1_violet_co.paa" // Bottom
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_vest_arc_top.rvmat", // Top
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_vest_arc_bottom.rvmat" // Bottom
        };
    };
};

// ACE Arsenal Extended: Customs in "Helmets" and "Uniforms", ARC in "Vests"
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_ARC_Violet  { model = "solar_60th_Helmets"; Customs = "Violet"; };
        class solar_60th_Uniform_ARC_Violet { model = "solar_60th_Uniforms"; Customs = "Violet"; };
        class solar_60th_Vest_ARC_Violet    { model = "solar_60th_Vests"; ARC = "Violet"; };
    };
};
