class CfgPatches {
    class solar_60th_uniform_Headgear_Engineer {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Engineer_Base"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_helmets"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_helmets_helmet_engineer;

    // Texture variants go below, inheriting solar_60th_Helmet_Engineer
    class solar_60th_Helmet_Engineer: wps_helmets_helmet_engineer {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone Engineer Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every Engineer helmet inherits it
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\Engineer.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\EngineerLight.rvmat", // Light
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };

    // WPS texture until ours come in
    class solar_60th_Helmet_Engineer_Base: solar_60th_Helmet_Engineer {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Engineer Helmet (Base)";
        solar_60th_mineDetector = 1; // Mine Detector HUD (equipment\Engineering\Detector)
    };
};

// ACE Arsenal Extended: the "Misc Helmets" entry (Headgear\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Engineer_Base { model = "solar_60th_Helmets_Misc"; Helmet = "Engineer"; };
    };
};
