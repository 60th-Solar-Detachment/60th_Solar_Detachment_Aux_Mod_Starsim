class CfgPatches {
    class solar_60th_vehicles {
        name = "60th Solar Detachment - Vehicles";
        author = "Caleb";
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {};
    };
};

// Every 60th vehicle sits under BLUFOR > [60th] Solar Detachment in Eden and Zeus,
// split into these subcategories (Air/ and Ground/ subfolders)
class CfgFactionClasses {
    class solar_60th_faction {
        displayName = "[60th] Solar Detachment";
        priority = 1;
        side = 1;
        icon = "\z\solar_60th\addons\data\60th_sd_logo_ca.paa";
    };
};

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
