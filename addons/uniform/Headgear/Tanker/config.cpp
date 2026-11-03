class CfgPatches {
    class solar_60th_uniform_Headgear_Tanker {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Tanker_Base"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_helmets"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_helmets_helmet_tanker;

    // Texture variants go below, inheriting solar_60th_Helmet_Tanker
    class solar_60th_Helmet_Tanker: wps_helmets_helmet_tanker {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone Tanker Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every Tanker helmet inherits it
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\Phase2Tanker.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };

    // WPS texture until ours come in
    class solar_60th_Helmet_Tanker_Base: solar_60th_Helmet_Tanker {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Tanker Helmet (Base)";
    };
};

// ACE Arsenal Extended: the "Misc Helmets" entry (Headgear\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Tanker_Base { model = "solar_60th_Helmets_Misc"; Helmet = "Tanker"; };
    };
};
