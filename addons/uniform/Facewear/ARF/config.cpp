class CfgPatches {
    class solar_60th_uniform_Facewear_ARF {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"Indecisive_Armoury_units", "ls_activecamo"};
    };
};

// LS active camo: blank texture + LS's active camo material
#define AC_TEX "\ls\core\addons\data\textures\blank_ca.paa"
#define AC_MAT "\ls\core\addons\data\materials\activeCamo.rvmat"

class CfgGlasses {
    // Indecisive Armoury
    class IDA_Scout_Harness;
    class IDA_Recon_Harness_Kama;

    class solar_60th_Harness_Scout: IDA_Scout_Harness {
        scope = 2;
        displayName = "[60th] ARF Chest Harness";
        ls_activeCamo_camoItem = "solar_60th_Harness_Scout_AC"; // LS active camo version
    };

    class solar_60th_Harness_Recon_Kama: IDA_Recon_Harness_Kama {
        scope = 2;
        displayName = "[60th] ARF Chest Harness + Kama";
        ls_activeCamo_camoItem = "solar_60th_Harness_Recon_Kama_AC"; // LS active camo version
    };

    // Active Camo versions. IDA shows each part by giving its slot a texture, so only the visible slots get camo
    class solar_60th_Harness_Scout_AC: solar_60th_Harness_Scout {
        scope = 1;
        scopeArsenal = 0; // hide from the arsenal (scope 1 alone is not enough, IDA sets scopeArsenal = 2)
        hiddenSelectionsTextures[] = {
            AC_TEX, // Recon_Harness
            "", "", "", "", "", "", "", "", "", "", "", "", "", "", ""
        };
        hiddenSelectionsMaterials[] = {
            AC_MAT, // Recon_Harness
            "", "", "", "", "", "", "", "", "", "", "", "", "", "", ""
        };
    };

    class solar_60th_Harness_Recon_Kama_AC: solar_60th_Harness_Recon_Kama {
        scope = 1;
        scopeArsenal = 0; // hide from the arsenal (scope 1 alone is not enough, IDA sets scopeArsenal = 2)
        hiddenSelectionsTextures[] = {
            AC_TEX, // Recon_Harness
            "", "",
            AC_TEX, // KamaEp3
            "", "", "", "", "", "", "", "", "", "",
            AC_TEX, // ShoulderPadR
            ""
        };
        hiddenSelectionsMaterials[] = {
            AC_MAT, // Recon_Harness
            "", "",
            AC_MAT, // KamaEp3
            "", "", "", "", "", "", "", "", "", "",
            AC_MAT, // ShoulderPadR
            ""
        };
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
