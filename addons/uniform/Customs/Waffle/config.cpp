#include "..\script_customs.hpp"

class CfgPatches {
    class solar_60th_uniform_Customs_Waffle {
        units[] = {"solar_60th_Unit_ARC_Waffle"};
        weapons[] = {"solar_60th_Helmet_ARC_Waffle", "solar_60th_Uniform_ARC_Waffle"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Headgear_ARC", "solar_60th_uniform_Uniforms_ARC"};
    };
};

// Waffle: ARC armour and helmet
class CfgVehicles {
    // 60th (Uniforms\ARC)
    class solar_60th_Unit_ARC;

    class solar_60th_Unit_ARC_Waffle: solar_60th_Unit_ARC {
        displayName = "[60th] Clone (Waffle)";
        uniformClass = "solar_60th_Uniform_ARC_Waffle";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Waffle\data\60th_uniform_upper_waffle_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Customs\Waffle\data\60th_uniform_lower_waffle_co.paa", // Lower
            "\z\wps\addons\uniforms\data\arc\Phase2ARCArmorUndersuit_co.paa" // Undersuit
        };
    };
};

class CfgWeapons {
    // 60th (Headgear\ARC, Uniforms\ARC)
    class solar_60th_Helmet_ARC;
    class wps_uniforms_uniform_ARC;
    class solar_60th_Uniform_ARC: wps_uniforms_uniform_ARC {
        class ItemInfo;
    };

    class solar_60th_Helmet_ARC_Waffle: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Waffle)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Waffle\data\60th_helmet_arc_waffle_co.paa", // Helmet
            "\z\wps\addons\helmets\data\arc\ARCLight_co.paa", // Light
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
    };
    class solar_60th_Uniform_ARC_Waffle: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 ARC Armour (Waffle)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_ARC_Waffle");
    };
};

// ACE Arsenal Extended: the Customs category of "Helmets" and "Uniforms"
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_ARC_Waffle  { model = "solar_60th_Helmets"; Customs = "Waffle"; };
        class solar_60th_Uniform_ARC_Waffle { model = "solar_60th_Uniforms"; Customs = "Waffle"; };
    };
};
