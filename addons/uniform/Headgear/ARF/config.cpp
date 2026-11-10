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

    // Texture variants go below, inheriting solar_60th_Helmet_ARF.
    // Unlike the other helmet folders this one is in the arsenal itself: the arsenal's ARF kit and item list hand out
    // solar_60th_Helmet_ARF, and a hidden (scope 1) helmet never shows in ACE Arsenal, so ARFs couldn't pick theirs
    class solar_60th_Helmet_ARF: wps_helmets_helmet_arf {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Clone ARF Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every ARF helmet inherits it
        // 60th ARF Base texture on the plastoid material (no thermal stage, so it still shows on thermal)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Headgear\ARF\data\60th_helmet_arf_base_co.paa", // Helmet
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

    // The same helmet under its old name, kept for saved loadouts and the ARF unit. Out of the arsenal so it doesn't
    // show twice
    class solar_60th_Helmet_ARF_Base: solar_60th_Helmet_ARF {
        scope = 2;
        scopeArsenal = 0;
        displayName = "[60th] Clone ARF Helmet (Base)";
    };
};

// ACE Arsenal Extended: one "Helmets" entry for every helmet (Headgear\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_ARF { model = "solar_60th_Helmets"; ARF = "ARF"; };
    };
};
