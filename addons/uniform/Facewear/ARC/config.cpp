class CfgPatches {
    class solar_60th_uniform_Facewear_ARC {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"Indecisive_Armoury_units"};
    };
};

class CfgGlasses {
    // Indecisive Armoury
    class IDA_KamaCW_PauldronARC;

    class solar_60th_Kama_Pauldron_ARC: IDA_KamaCW_PauldronARC {
        scope = 2;
        displayName = "[60th] ARC Kama + Pauldron";
    };
};

// ACE Arsenal Extended: collapses every ARC facewear into one "ARC Facewear" entry
class XtdGearModels {
    class CfgGlasses {
        class solar_60th_Facewear_ARC {
            label = "ARC Facewear";
            author = "Caleb";
            options[] = { "Standard" };

            class Standard {
                label = "Standard";
                values[] = { "Kama_Pauldron" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Kama_Pauldron { label = "Kama + Pauldron"; description = "ARC Kama + Pauldron"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgGlasses {
        class solar_60th_Kama_Pauldron_ARC { model = "solar_60th_Facewear_ARC"; Standard = "Kama_Pauldron"; };
    };
};
