#include "..\script_customs.hpp"

class CfgPatches {
    class solar_60th_uniform_Customs_Caleb {
        units[] = {"solar_60th_Unit_Airborne_Caleb"};
        weapons[] = {"solar_60th_Uniform_Airborne_Caleb", "solar_60th_Helmet_ARF_Caleb"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Uniforms_Airborne", "solar_60th_uniform_Headgear_ARF", "solar_60th_uniform_Facewear_ARF"};
    };
};

// Caleb: ARF kit. P2 armour, ARF helmet and ARF flap.
// The armour keeps its old Airborne class names so saved loadouts still find it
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
    // 60th (Uniforms\Airborne, Headgear\ARF)
    class wps_uniforms_uniform_P2;
    class solar_60th_Uniform_Airborne: wps_uniforms_uniform_P2 {
        class ItemInfo;
    };
    class solar_60th_Helmet_ARF;

    class solar_60th_Uniform_Airborne_Caleb: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARF Armour (Caleb)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_Airborne_Caleb");
    };

    class solar_60th_Helmet_ARF_Caleb: solar_60th_Helmet_ARF {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARF Helmet (Caleb)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Caleb\data\60th_helmet_arf_caleb_co.paa", // Helmet
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
    };
};

class CfgGlasses {
    // 60th (Facewear\ARF)
    class solar_60th_Facewear_ARF_Flap;

    class solar_60th_Facewear_ARF_Flap_Caleb: solar_60th_Facewear_ARF_Flap {
        scope = 2;
        displayName = "[60th] ARF Flap (Caleb)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Caleb\data\60th_facewear_arf_caleb_co.paa"
        };
    };
};

// ACE Arsenal Extended: the ARF category of "Uniforms", "Helmets" and "Facewear"
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_Airborne_Caleb { model = "solar_60th_Uniforms"; ARF = "ARF_Caleb"; };
        class solar_60th_Helmet_ARF_Caleb       { model = "solar_60th_Helmets"; ARF = "ARF_Caleb"; };
    };
    class CfgGlasses {
        class solar_60th_Facewear_ARF_Flap_Caleb { model = "solar_60th_Facewear_Visors"; ARF = "ARF_Caleb"; };
    };
};
