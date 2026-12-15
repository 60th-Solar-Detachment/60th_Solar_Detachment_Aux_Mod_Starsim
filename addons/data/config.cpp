class CfgPatches {
    class solar_60th_main {
        name = "60th Solar Detachment Aux Mod";
        author = "Caleb";
        url = "";
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {
            "cba_main",
            "ace_main",
            "3AS_Main",                 // 3AS
            "ls_main",                  // Legion Studios
            "Indecisive_Armoury_units", // IDA units
            "IDA_Republic",             // IDA Republic weapons
            "JLTS_core"                 // JLTS
        };
        version = "1.7.1.0";
    };
};

// BLUFOR > [60th] Solar Detachment. units and vehicles add their own subcategories
class CfgFactionClasses {
    class solar_60th_faction {
        displayName = "[60th] Solar Detachment";
        priority = 1;
        side = 1;
        icon = "\z\solar_60th\addons\data\60th_sd_logo_ca.paa";
    };
};

// shows up as a category when saving a custom composition in Eden
class CfgEditorSubcategories {
    class solar_60th_compositions {
        displayName = "60th Solar Detachment";
    };
};
