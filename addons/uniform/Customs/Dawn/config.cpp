#include "..\script_customs.hpp"

class CfgPatches {
    class solar_60th_uniform_Customs_Dawn {
        units[] = {"solar_60th_Unit_Airborne_Dawn"};
        weapons[] = {"solar_60th_Helmet_Airborne_Dawn", "solar_60th_Uniform_Airborne_Dawn"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Headgear_Phase2", "solar_60th_uniform_Uniforms_Airborne"};
    };
};

// Dawn: Airborne armour and helmet (with the Squad Lead Panel). Dawn's jetpack is with the other jetpacks (Backpacks)
class CfgVehicles {
    // 60th (Uniforms\Airborne)
    class solar_60th_Unit_Airborne;

    class solar_60th_Unit_Airborne_Dawn: solar_60th_Unit_Airborne {
        displayName = "[60th] Clone (Dawn)";
        uniformClass = "solar_60th_Uniform_Airborne_Dawn";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Dawn\data\60th_uniform_upper_dawn_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Customs\Dawn\data\60th_uniform_lower_dawn_co.paa", // Lower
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
    // 60th (Headgear\Phase2, Uniforms\Airborne)
    class solar_60th_Helmet_Phase2;
    class wps_uniforms_uniform_P2;
    class solar_60th_Uniform_Airborne: wps_uniforms_uniform_P2 {
        class ItemInfo;
    };

    // The 60th Phase 2 helmet (HUD and helmet cam) in Dawn's texture, plus the Airborne extras
    class solar_60th_Helmet_Airborne_Dawn: solar_60th_Helmet_Phase2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Dawn)";
        solar_60th_hud_notify[] = {"airborne"}; // HUD Notifications panel rows: airborne condition set on the Squad Lead Panel
        solar_60th_slPanel = 1; // Squad Lead Panel (equipment\SquadLead)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Dawn\data\60th_helmet_phase2_dawn_co.paa", // Helmet
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_phase2.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };
    class solar_60th_Uniform_Airborne_Dawn: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Dawn)";
        CUSTOM_UNIFORM_INFO("solar_60th_Unit_Airborne_Dawn");
    };
};

// ACE Arsenal Extended: the Airborne category of "Helmets" and "Uniforms"
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Airborne_Dawn  { model = "solar_60th_Helmets"; Airborne = "Dawn"; };
        class solar_60th_Uniform_Airborne_Dawn { model = "solar_60th_Uniforms"; Airborne = "ABN_Dawn"; };
    };
};
