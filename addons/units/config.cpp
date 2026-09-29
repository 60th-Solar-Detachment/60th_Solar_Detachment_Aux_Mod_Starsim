class CfgPatches {
    class solar_60th_units {
        name = "60th Solar Detachment - Units";
        author = "Caleb";
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"cba_xeh", "solar_60th_vehicles"};
    };
};

// Soldiers sit under BLUFOR > [60th] Solar Detachment (faction defined in the vehicles addon),
// one subcategory per role folder
class CfgEditorSubcategories {
    class solar_60th_edSubcat_ARC {
        displayName = "ARC";
    };
    class solar_60th_edSubcat_Airborne {
        displayName = "Airborne";
    };
    class solar_60th_edSubcat_ARF {
        displayName = "ARF";
    };
};
