class CfgPatches {
    class solar_60th_uniform_Headgear_ARF {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_ARF", "solar_60th_Helmet_ARF_Base"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_helmets"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class H_HelmetO_ViperSP_hex_F;
    class wps_helmets_helmet_arf: H_HelmetO_ViperSP_hex_F {
        class ItemInfo;
    };

    // variants below. this one's scope 2 unlike the others because the ARF kit gives solar_60th_Helmet_ARF and
    // hidden helmets don't show in the arsenal
    class solar_60th_Helmet_ARF: wps_helmets_helmet_arf {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Clone ARF Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every ARF helmet inherits it
        // plastoid, no thermal stage
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\ARF\Helmet\data\60th_helmet_arf_base_co.paa", // Helmet
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_arf.rvmat", // Helmet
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

    // old name, kept for saved loadouts + the ARF unit. hidden so it's not listed twice
    class solar_60th_Helmet_ARF_Base: solar_60th_Helmet_ARF {
        scope = 2;
        scopeArsenal = 0;
        displayName = "[60th] Clone ARF Helmet (Base)";
    };
};

// ACEAX helmets
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_ARF { model = "solar_60th_Helmets"; ARF = "ARF"; };
    };
};
