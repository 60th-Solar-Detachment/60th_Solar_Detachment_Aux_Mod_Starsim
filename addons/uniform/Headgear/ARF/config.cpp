class CfgPatches {
    class solar_60th_uniform_Headgear_ARF {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_ARF", "solar_60th_Helmet_ARF_AC"};
        requiredVersion = 2.0;
        requiredAddons[] = {"ls_characters_clone", "ls_activecamo"};
    };
};

class CfgWeapons {
    // Legion Studios
    class ls_cloneHelmet_arf;

    class solar_60th_Helmet_ARF: ls_cloneHelmet_arf {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone P1 ARF Helmet";
        ls_activeCamo_camoItem = "solar_60th_Helmet_ARF_AC"; // LS active camo version
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), the active camo version inherits it
    };

    // Active Camo version: blank textures + LS's active camo material. Scop 1 keeps it out of the arsenal
    class solar_60th_Helmet_ARF_AC: solar_60th_Helmet_ARF {
        scope = 1;
        scopeArsenal = 0;
        ls_common_hideHead = 0;
        hiddenSelectionsTextures[] = {
            "\ls\core\addons\data\textures\blank_ca.paa", // Helmet
            "\ls\core\addons\data\textures\blank_ca.paa"  // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\ls\core\addons\data\materials\activeCamo.rvmat", // Helmet
            "\ls\core\addons\data\materials\activeCamo.rvmat"  // Visor
        };
    };
};



// ACE Arsenal Extended: collapses every ARF helmet texture into one "P1 ARF Helmet" entry
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Helmets_ARF {
            label = "P1 ARF Helmet";
            author = "Caleb";
            options[] = { "Standard" };

            class Standard {
                label = "Standard";
                values[] = { "Base" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Base { label = "Base"; description = "Standard P1 ARF Helmet"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_ARF { model = "solar_60th_Helmets_ARF"; Standard = "Base"; };
    };
};
