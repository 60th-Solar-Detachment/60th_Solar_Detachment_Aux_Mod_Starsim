class CfgPatches {
    class solar_60th_uniform_Headgear_Airborne {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Airborne_Base", "solar_60th_Helmet_Airborne_Dawn"};
        requiredVersion = 2.0;
        requiredAddons[] = {"ls_characters_clone"};
    };
};

class CfgWeapons {
    // Legion Studios
    class ls_cloneHelmet_airborne;

    class solar_60th_Helmet_Airborne: ls_cloneHelmet_airborne {
        scope = 1;
        scopeArsenal = 0;
        displayName = "[60th] Clone Airborne Helmet";
    };

    class solar_60th_Helmet_Airborne_Dawn: solar_60th_Helmet_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Dawn)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_helmet_airborne_dawn_co.paa", // camo1
            "\z\solar_60th\addons\uniform\data\60_helmet_airborne_dawn_co.paa"  // visor
        };
    };

    class solar_60th_Helmet_Airborne_Base: solar_60th_Helmet_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Base)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_helmet_airborne_base_co.paa", // camo1
            "\z\solar_60th\addons\uniform\data\60_helmet_airborne_base_co.paa"  // visor
        };
    };
};

// ACE Arsenal Extended: collapses every airborne helmet texture into one "Airborne Helmet" entry
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Helmets_Airborne {
            label = "Airborne Helmet";
            author = "Caleb";
            options[] = { "Standard", "Customs" };

            class Standard {
                label = "Standard";
                values[] = { "Base" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Base { label = "Base"; description = "Standard Airborne Helmet"; };
            };
            class Customs {
                label = "Customs";
                values[] = { "Dawn" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Dawn { label = "Dawn"; description = "Custom Airborne Helmet"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Airborne_Base { model = "solar_60th_Helmets_Airborne"; Standard = "Base"; };
        class solar_60th_Helmet_Airborne_Dawn { model = "solar_60th_Helmets_Airborne"; Customs = "Dawn"; };
    };
};
