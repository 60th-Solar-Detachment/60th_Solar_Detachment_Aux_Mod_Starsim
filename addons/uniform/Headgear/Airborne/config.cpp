class CfgPatches {
    class solar_60th_uniform_Headgear_Airborne {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Airborne_Base", "solar_60th_Helmet_Airborne_Dawn", "solar_60th_Helmet_Airborne_Dev"};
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

    // Starts as a copy of the Base texture, swap 60_helmet_airborne_dev_co.paa to retexture it.
    // The only helmet with the 60th HUD while it's being tested (equipment\HUD)
    class solar_60th_Helmet_Airborne_Dev: solar_60th_Helmet_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Dev)";
        solar_60th_hud = 1;
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_helmet_airborne_dev_co.paa", // camo1
            "\z\solar_60th\addons\uniform\data\60_helmet_airborne_dev_co.paa"  // visor
        };
    };
};

// ACE Arsenal Extended: collapses every airborne helmet texture into one "Airborne Helmet" entry
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Helmets_Airborne {
            label = "Airborne Helmet";
            author = "Caleb";
            options[] = { "Standard", "Customs", "Dev" };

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
            class Dev {
                label = "Dev";
                values[] = { "Dev" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Dev { label = "Dev"; description = "Dev Airborne Helmet"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Airborne_Base { model = "solar_60th_Helmets_Airborne"; Standard = "Base"; };
        class solar_60th_Helmet_Airborne_Dawn { model = "solar_60th_Helmets_Airborne"; Customs = "Dawn"; };
        class solar_60th_Helmet_Airborne_Dev { model = "solar_60th_Helmets_Airborne"; Dev = "Dev"; };
    };
};
