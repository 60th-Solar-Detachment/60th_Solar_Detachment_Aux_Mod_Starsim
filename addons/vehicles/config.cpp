class CfgPatches {
    class solar_60th_vehicles {
        name = "60th Solar Detachment - Vehicles";
        author = "Caleb";
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_main"};
    };
};

// Every 60th vehicle sits under BLUFOR > [60th] Solar Detachment in Eden and Zeus (faction in data\config.cpp),
// split into these subcategories (Air/ and Ground/ subfolders)
class CfgEditorSubcategories {
    class solar_60th_edSubcat_Helicopters {
        displayName = "Helicopters";
    };
    class solar_60th_edSubcat_Planes {
        displayName = "Planes";
    };
    class solar_60th_edSubcat_Armour {
        displayName = "Armour";
    };
    class solar_60th_edSubcat_Transport {
        displayName = "Transport";
    };
};
