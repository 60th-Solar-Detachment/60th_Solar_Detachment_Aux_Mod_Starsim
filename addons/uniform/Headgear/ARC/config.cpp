class CfgPatches {
    class solar_60th_uniform_Headgear_ARC {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_ARC_Base", "solar_60th_Helmet_ARC_Medic"};
        requiredVersion = 2.0;
        requiredAddons[] = {"ls_characters_clone"};
    };
};

class CfgWeapons {
    // Legion Studios
    class ls_cloneHelmet_arc;

    class solar_60th_Helmet_ARC: ls_cloneHelmet_arc {
        scope = 1;
        scopeArsenal = 0;
        displayName = "[60th] Clone ARC Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every ARC helmet inherits it
    };

    class solar_60th_Helmet_ARC_Base: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Base)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_helmet_arc_base_co.paa", // camo1
            "\z\solar_60th\addons\uniform\data\60_helmet_arc_base_co.paa"  // visor
        };
    };

    class solar_60th_Helmet_ARC_Medic: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Medic)";
        solar_60th_medScanner = 1; // Med Scanner squad medical HUD (equipment\Medical\Scanner)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_helmet_arc_medic_co.paa", // camo1
            "\z\solar_60th\addons\uniform\data\60_helmet_arc_medic_co.paa"  // visor
        };
    };
};


// ACE Arsenal Extended: collapses every ARC helmet texture into one "ARC Helmet" entry
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Helmets_ARC {
            label = "ARC Helmet";
            author = "Caleb";
            options[] = { "Standard" };

            class Standard {
                label = "Standard";
                values[] = { "Base", "Medic" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Base { label = "Base"; description = "Standard ARC Helmet"; };
                class Medic { label = "Medic"; description = "ARC Medic Helmet"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_ARC_Base { model = "solar_60th_Helmets_ARC"; Standard = "Base"; };
        class solar_60th_Helmet_ARC_Medic { model = "solar_60th_Helmets_ARC"; Standard = "Medic"; };
    };
};
