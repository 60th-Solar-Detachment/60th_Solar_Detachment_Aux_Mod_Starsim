class CfgPatches {
    class solar_60th_uniform_Headgear_ARF {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_ARF"};
        requiredVersion = 2.0;
        requiredAddons[] = {"ls_characters_clone"};
    };
};

class CfgWeapons {
    // Legion Studios
    class ls_cloneHelmet_arf;

    class solar_60th_Helmet_ARF: ls_cloneHelmet_arf {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone P1 ARF Helmet";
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
