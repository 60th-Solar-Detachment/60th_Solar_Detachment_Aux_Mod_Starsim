#include "..\..\..\script_customs.hpp"

class CfgPatches {
    class solar_60th_uniform_Customs_Caleb_Uniform {
        units[] = {"solar_60th_Unit_ARF_Caleb"};
        weapons[] = {"solar_60th_Uniform_ARF_Caleb"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Uniforms_Airborne"};
    };
};

class CfgVehicles {
    // 60th (Airborne\Uniform: the P2 armour base)
    class solar_60th_Unit_Airborne;

    class solar_60th_Unit_ARF_Caleb: solar_60th_Unit_Airborne {
        displayName = "[60th] Clone (Caleb)";
        uniformClass = "solar_60th_Uniform_ARF_Caleb";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\ARF\Caleb\Uniform\data\60th_uniform_upper_caleb_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Customs\ARF\Caleb\Uniform\data\60th_uniform_lower_caleb_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2\Phase2ArmorUndersuit_co.paa" // Undersuit
        };
    };
};

class CfgWeapons {
    // 60th (Airborne\Uniform: the P2 armour base)
    class wps_uniforms_uniform_P2;
    class solar_60th_Uniform_Airborne: wps_uniforms_uniform_P2 {
        class ItemInfo;
    };

    class solar_60th_Uniform_ARF_Caleb: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARF Armour (Caleb)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_ARF_Caleb");
    };
};

// ACE Arsenal Extended: "Custom Uniforms" (Customs\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_ARF_Caleb      { model = "solar_60th_Uniforms_Customs"; ARF = "Caleb"; };
    };
};
