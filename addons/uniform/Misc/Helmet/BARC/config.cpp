class CfgPatches {
    class solar_60th_uniform_Headgear_BARC {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_BARC_Base"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_helmets"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_helmets_helmet_barc;

    // variants below
    class solar_60th_Helmet_BARC: wps_helmets_helmet_barc {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone BARC Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every BARC helmet inherits it
        // no thermal stage so it shows on thermal
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\Phase2BARC.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };

    // WPS texture until ours come in
    class solar_60th_Helmet_BARC_Base: solar_60th_Helmet_BARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone BARC Helmet (Base)";
    };
};

// ACEAX misc helmets
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_BARC_Base { model = "solar_60th_Helmets_Misc"; Helmet = "BARC"; };
    };
};
