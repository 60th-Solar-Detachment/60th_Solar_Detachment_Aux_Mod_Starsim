#include "..\..\..\script_customs.hpp"

class CfgPatches {
    class solar_60th_uniform_Customs_Dawn_Uniform {
        units[] = {"solar_60th_Unit_Airborne_Dawn"};
        weapons[] = {"solar_60th_Uniform_Airborne_Dawn"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Uniforms_Airborne"};
    };
};

class CfgVehicles {
    // 60th (Airborne\Uniform)
    class solar_60th_Unit_Airborne;

    class solar_60th_Unit_Airborne_Dawn: solar_60th_Unit_Airborne {
        displayName = "[60th] Clone (Dawn)";
        uniformClass = "solar_60th_Uniform_Airborne_Dawn";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Airborne\Dawn\Uniform\data\60th_uniform_upper_dawn_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Customs\Airborne\Dawn\Uniform\data\60th_uniform_lower_dawn_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2\Phase2ArmorUndersuit_co.paa" // Undersuit
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_upper_phase2.rvmat", // Upper
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_lower_phase2.rvmat", // Lower
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ArmorUndersuit.rvmat" // Undersuit
        };
    };
};

class CfgWeapons {
    // 60th (Airborne\Uniform)
    class wps_uniforms_uniform_P2;
    class solar_60th_Uniform_Airborne: wps_uniforms_uniform_P2 {
        class ItemInfo;
    };

    class solar_60th_Uniform_Airborne_Dawn: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Dawn)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_Airborne_Dawn");
    };
};

// ACE Arsenal Extended: "Custom Uniforms" (Customs\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_Airborne_Dawn { model = "solar_60th_Uniforms_Customs"; Airborne = "Dawn"; };
    };
};
