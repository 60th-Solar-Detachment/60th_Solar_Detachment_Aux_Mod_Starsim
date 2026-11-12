#include "..\..\..\script_customs.hpp"

class CfgPatches {
    class solar_60th_uniform_Customs_Violet_Uniform {
        units[] = {"solar_60th_Unit_ARC_Violet"};
        weapons[] = {"solar_60th_Uniform_ARC_Violet"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Uniforms_ARC"};
    };
};

class CfgVehicles {
    // 60th (ARC\Uniform)
    class solar_60th_Unit_ARC;

    class solar_60th_Unit_ARC_Violet: solar_60th_Unit_ARC {
        displayName = "[60th] Clone (Violet)";
        uniformClass = "solar_60th_Uniform_ARC_Violet";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\ARC\Violet\Uniform\data\60th_uniform_upper_violet_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Customs\ARC\Violet\Uniform\data\60th_uniform_lower_violet_co.paa", // Lower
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
    // 60th (ARC\Uniform)
    class wps_uniforms_uniform_ARC;
    class solar_60th_Uniform_ARC: wps_uniforms_uniform_ARC {
        class ItemInfo;
    };

    class solar_60th_Uniform_ARC_Violet: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 ARC Armour (Violet)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_ARC_Violet");
    };
};

// ACE Arsenal Extended: "Custom Uniforms" (Customs\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_ARC_Violet { model = "solar_60th_Uniforms_Customs"; ARC = "Violet"; };
    };
};
