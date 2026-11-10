#include "..\script_customs.hpp"

class CfgPatches {
    class solar_60th_uniform_Customs_Cake {
        units[] = {"solar_60th_Unit_Airborne_Cake"};
        weapons[] = {"solar_60th_Helmet_Airborne_Cake", "solar_60th_Uniform_Airborne_Cake"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Headgear_Airborne", "solar_60th_uniform_Uniforms_Airborne"};
    };
};

// Cake: Airborne armour and helmet
class CfgVehicles {
    // 60th (Uniforms\Airborne)
    class solar_60th_Unit_Airborne;

    class solar_60th_Unit_Airborne_Cake: solar_60th_Unit_Airborne {
        displayName = "[60th] Clone (Cake)";
        uniformClass = "solar_60th_Uniform_Airborne_Cake";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Cake\data\60th_uniform_upper_cake_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Customs\Cake\data\60th_uniform_lower_cake_co.paa", // Lower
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
    // 60th (Headgear\Airborne, Uniforms\Airborne)
    class solar_60th_Helmet_Airborne;
    class wps_uniforms_uniform_P2;
    class solar_60th_Uniform_Airborne: wps_uniforms_uniform_P2 {
        class ItemInfo;
    };

    class solar_60th_Helmet_Airborne_Cake: solar_60th_Helmet_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Cake)";
        solar_60th_mineDetector = 1; // Mine Detector HUD (equipment\Engineering\Detector)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Cake\data\60th_helmet_abn_cake_co.paa", // Helmet
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_airborne.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };
    class solar_60th_Uniform_Airborne_Cake: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Cake)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_Airborne_Cake");
    };
};

// ACE Arsenal Extended: the Customs category of "Helmets" and "Uniforms"
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Airborne_Cake  { model = "solar_60th_Helmets"; Customs = "Cake"; };
        class solar_60th_Uniform_Airborne_Cake { model = "solar_60th_Uniforms"; Customs = "Cake"; };
    };
};
