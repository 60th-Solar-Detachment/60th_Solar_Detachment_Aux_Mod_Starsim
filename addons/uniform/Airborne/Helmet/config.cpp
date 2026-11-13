class CfgPatches {
    class solar_60th_uniform_Headgear_Airborne {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Airborne_Base", "solar_60th_Helmet_Airborne_Medic", "solar_60th_Helmet_Airborne_Engineer"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_helmets"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class H_HelmetO_ViperSP_hex_F;
    class wps_helmets_helmet_airborne: H_HelmetO_ViperSP_hex_F {
        class ItemInfo;
    };

    // Texture variants go below, inheriting solar_60th_Helmet_Airborne. Dawn's is in Customs\Airborne\Dawn
    class solar_60th_Helmet_Airborne: wps_helmets_helmet_airborne {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone Airborne Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every Airborne helmet inherits it
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\Phase2Airborne.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
        solar_60th_hud_notify[] = {"airborne"}; // HUD Notifications panel rows: airborne condition set on the Squad Lead Panel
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

    class solar_60th_Helmet_Airborne_Base: solar_60th_Helmet_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Base)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Airborne\Helmet\data\60th_helmet_abn_base_co.paa", // Helmet
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_airborne.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };
    class solar_60th_Helmet_Airborne_Medic: solar_60th_Helmet_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Medic)";
        solar_60th_medScanner = 1; // Med Scanner squad medical HUD (equipment\Medical\Scanner)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Airborne\Helmet\data\60th_helmet_abn_medic_co.paa", // Helmet
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_airborne.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };
    class solar_60th_Helmet_Airborne_Engineer: solar_60th_Helmet_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Engineer)";
        solar_60th_mineDetector = 1; // Mine Detector HUD (equipment\Engineering\Detector)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Airborne\Helmet\data\60th_helmet_abn_engineer_co.paa", // Helmet
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_airborne.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };
};

// ACE Arsenal Extended: one "Helmets" entry for every helmet (Common\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Airborne_Base { model = "solar_60th_Helmets"; Airborne = "Airborne"; };
        class solar_60th_Helmet_Airborne_Medic { model = "solar_60th_Helmets"; Airborne = "Medic"; };
        class solar_60th_Helmet_Airborne_Engineer { model = "solar_60th_Helmets"; Airborne = "ABN_Engineer"; };
    };
};
