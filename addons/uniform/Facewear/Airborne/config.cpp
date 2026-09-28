class CfgPatches {
    class solar_60th_uniform_Facewear_Airborne {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"Indecisive_Armoury_units"};
    };
};

class CfgGlasses {
    // Indecisive Armoury
    class IDA_Airborne_Harness;
    class IDA_Airborne_Harness_Kama;

    class solar_60th_Harness_Airborne: IDA_Airborne_Harness {
        scope = 2;
        displayName = "[60th] Airborne Chest Harness";
    };

    class solar_60th_Harness_Airborne_Kama: IDA_Airborne_Harness_Kama {
        scope = 2;
        displayName = "[60th] Airborne Chest Harness + Kama";
    };
};

// ACE Arsenal Extended: collapses every Airborne facewear into one "Airborne Facewear" entry
class XtdGearModels {
    class CfgGlasses {
        class solar_60th_Facewear_Airborne {
            label = "Airborne Facewear";
            author = "Caleb";
            options[] = { "Standard" };

            class Standard {
                label = "Standard";
                values[] = { "Harness", "Harness_Kama" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Harness { label = "Harness"; description = "Airborne Chest Harness"; };
                class Harness_Kama { label = "Harness + Kama"; description = "Airborne Chest Harness + Kama"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgGlasses {
        class solar_60th_Harness_Airborne      { model = "solar_60th_Facewear_Airborne"; Standard = "Harness"; };
        class solar_60th_Harness_Airborne_Kama { model = "solar_60th_Facewear_Airborne"; Standard = "Harness_Kama"; };
    };
};
