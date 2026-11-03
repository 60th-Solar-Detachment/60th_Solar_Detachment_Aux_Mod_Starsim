#include "..\script_customs.hpp"

class CfgPatches {
    class solar_60th_uniform_Customs_Caleb {
        units[] = {"solar_60th_Unit_Airborne_Caleb"};
        weapons[] = {"solar_60th_Uniform_Airborne_Caleb"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Uniforms_Airborne"};
    };
};

// Caleb: Airborne armour
class CfgVehicles {
    // 60th (Uniforms\Airborne)
    class solar_60th_Unit_Airborne;

    class solar_60th_Unit_Airborne_Caleb: solar_60th_Unit_Airborne {
        displayName = "[60th] Clone (Caleb)";
        uniformClass = "solar_60th_Uniform_Airborne_Caleb";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Caleb\data\60th_uniform_upper_caleb_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Customs\Caleb\data\60th_uniform_lower_caleb_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2\Phase2ArmorUndersuit_co.paa" // Undersuit
        };
    };
};

class CfgWeapons {
    // 60th (Uniforms\Airborne)
    class wps_uniforms_uniform_P2;
    class solar_60th_Uniform_Airborne: wps_uniforms_uniform_P2 {
        class ItemInfo;
    };

    class solar_60th_Uniform_Airborne_Caleb: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Caleb)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_Airborne_Caleb");
    };
};

// ACE Arsenal Extended: the Customs category of "Uniforms"
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_Airborne_Caleb { model = "solar_60th_Uniforms"; Customs = "Caleb"; };
    };
};
