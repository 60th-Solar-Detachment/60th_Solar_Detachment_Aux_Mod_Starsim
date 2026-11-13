class CfgPatches {
    class solar_60th_uniform_Headgear_Pilot {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Pilot_Base"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_helmets"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_helmets_helmet_p2_pilot;

    // Texture variants go below, inheriting solar_60th_Helmet_Pilot
    class solar_60th_Helmet_Pilot: wps_helmets_helmet_p2_pilot {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone Pilot Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every Pilot helmet inherits it
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\Phase2PilotUpper.rvmat", // Upper
            "\z\solar_60th\addons\uniform\data\thermal\Phase2PilotLower.rvmat", // Lower
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };

    // Pilot helmets: our upper and lower, WPS's visor
    class solar_60th_Helmet_Pilot_Base: solar_60th_Helmet_Pilot {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Pilot Helmet (Base)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Pilot\Helmet\data\60th_helmet_upper_pilot_base_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Pilot\Helmet\data\60th_helmet_lower_pilot_base_co.paa", // Lower
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
    };
};

// ACE Arsenal Extended: one "Helmets" entry for every helmet (Common\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Pilot_Base { model = "solar_60th_Helmets"; Pilot = "PLT_Base"; };
    };
};
