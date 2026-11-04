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
        version = "1.7.0.0";
    };
};

// BLUFOR > [60th] Solar Detachment in Eden and Zeus: every 60th soldier (units) and vehicle (vehicles). Each of
// those addons adds its own subcategories
class CfgFactionClasses {
    class solar_60th_faction {
        displayName = "[60th] Solar Detachment";
        priority = 1;
        side = 1;
        icon = "\z\solar_60th\addons\data\60th_sd_logo_ca.paa";
    };
};
