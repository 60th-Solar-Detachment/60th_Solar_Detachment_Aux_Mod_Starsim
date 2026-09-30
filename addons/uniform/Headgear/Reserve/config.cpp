class CfgPatches {
    class solar_60th_uniform_Headgear_Reserve {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Reserve"};
        requiredVersion = 2.0;
        requiredAddons[] = {"ls_characters_clone"};
    };
};

class CfgWeapons {
    // Legion Studios
    class ls_cloneHelmet_phase2;

    class solar_60th_Helmet_Reserve: ls_cloneHelmet_phase2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone P2 Reserve Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD)
    };
};


// ACE Arsenal Extended: collapses every Reserve helmet texture into one "P2 Reserve Helmet" entry
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Helmets_Reserve {
            label = "P2 Reserve Helmet";
            author = "Caleb";
            options[] = { "Standard" };

            class Standard {
                label = "Standard";
                values[] = { "Base" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Base { label = "Base"; description = "Standard P2 Reserve Helmet"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Reserve { model = "solar_60th_Helmets_Reserve"; Standard = "Base"; };
    };
};
