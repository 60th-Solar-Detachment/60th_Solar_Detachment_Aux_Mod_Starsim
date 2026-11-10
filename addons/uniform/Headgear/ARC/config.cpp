class CfgPatches {
    class solar_60th_uniform_Headgear_ARC {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_ARC_Base", "solar_60th_Helmet_ARC_Medic", "solar_60th_Helmet_ARC_Engineer"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_helmets"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class H_HelmetO_ViperSP_hex_F;
    class wps_helmets_helmet_arc: H_HelmetO_ViperSP_hex_F {
        class ItemInfo;
    };

    // Texture variants go below, inheriting solar_60th_Helmet_ARC. Custom ARC helmets are in Customs
    class solar_60th_Helmet_ARC: wps_helmets_helmet_arc {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone ARC Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every ARC helmet inherits it
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ARC.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\ARCLight.rvmat", // Light
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
        // Head armour 9 (WPS has 6), WPS's passThrough
        class ItemInfo: ItemInfo {
            class HitpointsProtectionInfo {
                class Head {
                    hitpointName = "HitHead";
                    armor = 9;
                    passThrough = 0.5;
                };
            };
        };
    };

    class solar_60th_Helmet_ARC_Base: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Base)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Headgear\ARC\data\60th_helmet_arc_base_co.paa", // Helmet
            "\z\wps\addons\helmets\data\arc\ARCLight_co.paa", // Light
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_arc.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\ARCLight.rvmat", // Light
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };
    class solar_60th_Helmet_ARC_Medic: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Medic)";
        solar_60th_medScanner = 1; // Med Scanner squad medical HUD (equipment\Medical\Scanner)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Headgear\ARC\data\60th_helmet_arc_medic_co.paa", // Helmet
            "\z\wps\addons\helmets\data\arc\ARCLight_co.paa", // Light
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_arc.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\ARCLight.rvmat", // Light
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };
    class solar_60th_Helmet_ARC_Engineer: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Engineer)";
        solar_60th_mineDetector = 1; // Mine Detector HUD (equipment\Engineering\Detector)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Headgear\ARC\data\60th_helmet_arc_engineer_co.paa", // Helmet
            "\z\wps\addons\helmets\data\arc\ARCLight_co.paa", // Light
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_arc.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\ARCLight.rvmat", // Light
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };
};

// ACE Arsenal Extended: one "Helmets" entry for every helmet (Headgear\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_ARC_Base { model = "solar_60th_Helmets"; ARC = "ARC_Base"; };
        class solar_60th_Helmet_ARC_Medic { model = "solar_60th_Helmets"; ARC = "ARC_Medic"; };
        class solar_60th_Helmet_ARC_Engineer { model = "solar_60th_Helmets"; ARC = "ARC_Engineer"; };
    };
};
