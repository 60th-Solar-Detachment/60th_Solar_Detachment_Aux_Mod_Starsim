class CfgPatches {
    class solar_60th_uniform_Facewear_ARF {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"Indecisive_Armoury_units"};
    };
};

class CfgGlasses {
    // Indecisive Armoury
    class IDA_Scout_Harness;
    class IDA_Recon_Harness_Kama;

    class solar_60th_Harness_Scout: IDA_Scout_Harness {
        scope = 2;
        displayName = "[60th] ARF Chest Harness";
    };

    class solar_60th_Harness_Recon_Kama: IDA_Recon_Harness_Kama {
        scope = 2;
        displayName = "[60th] ARF Chest Harness + Kama";
    };
};

// ACE Arsenal Extended: collapses every ARF facewear into one "ARF Facewear" entry
class XtdGearModels {
    class CfgGlasses {
        class solar_60th_Facewear_ARF {
            label = "ARF Facewear";
            author = "Caleb";
            options[] = { "Standard" };

            class Standard {
                label = "Standard";
                values[] = { "Harness", "Harness_Kama" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Harness { label = "Harness"; description = "ARF Chest Harness"; };
                class Harness_Kama { label = "Harness + Kama"; description = "ARF Chest Harness + Kama"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgGlasses {
        class solar_60th_Harness_Scout      { model = "solar_60th_Facewear_ARF"; Standard = "Harness"; };
        class solar_60th_Harness_Recon_Kama { model = "solar_60th_Facewear_ARF"; Standard = "Harness_Kama"; };
    };
};
