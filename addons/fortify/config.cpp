class CfgPatches {
    class solar_60th_fortify {
        name = "60th Solar Detachment - Fortify";
        author = "Caleb";
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.10;
        requiredAddons[] = {
            "cba_main",
            "cba_xeh",
            "cba_settings",
            "ace_common",
            "ace_interact_menu",
            "ace_fortify",
            "3AS_Structures2_HBarriers",
            "3AS_Prop_Barricades",
            "3AS_Structures_FOB",
            "3AS_Structures_ShieldGenerator",
            "3AS_Prop_Catwalks",
            "3AS_Static_Repeater",
            "3AS_Reoublic_Static_Keeradak",
            "ls_equipment",
            "SFA_Structure_tents",
            "SFA_Structure_Buildings",
            "solar_60th_vehicles_LAS",
            "solar_60th_vehicles_Logistical"
        };
    };
};

// ACE Fortify preset, auto registered at mission start unless Auto-Enable is off. Otherwise use the module,
// "#ace-fortify west solar_60th_republic -1" in chat as admin, or:
// [west, -1, ["solar_60th_republic"] call ace_fortify_fnc_getPlaceableSet] call ace_fortify_fnc_registerObjects;
// Everything's free so use -1 budget to hide the "$0".
// List is in objects.hpp so the preset and build times can't get out of sync.
// Logistics categories only work near a logistics vehicle, and each item has its own build time
#define ITEM(CLASS,COST,CATEGORY,TIME,LABEL) {CLASS, COST, CATEGORY}
class ACEX_Fortify_Presets {
    class solar_60th_republic {
        displayName = "60th - Republic";
        objects[] = {
            #include "objects.hpp"
        };
    };
};
#undef ITEM

#define ITEM(CLASS,COST,CATEGORY,TIME,LABEL) {CLASS, TIME, LABEL}
class solar_60th_Fortify {
    logisticsVehicles[] = {"solar_60th_ITT_Logistic"};
    logisticsRadius = 30;
    logisticsCategories[] = {"Large Tents", "FOB", "Big FOB", "Vehicles"};
    objects[] = {
        #include "objects.hpp"
    };
};
#undef ITEM

class Extended_PreInit_EventHandlers {
    class solar_60th_fortify {
        init = "call compileScript ['\z\solar_60th\addons\fortify\XEH_preInit.sqf']";
    };
};

class CfgVehicles {
    class Man;
    class CAManBase: Man {
        class ACE_SelfActions {
            class ace_fortify {
                insertChildren = "call solar_60th_fnc_fortifyAddActions";
            };
        };
    };
};

class CfgFunctions {
    class solar_60th {
        class fortify {
            file = "\z\solar_60th\addons\fortify\functions";
            class fortifyInit { postInit = 1; };
            class fortifyAddActions {};
            class fortifyCanDeploy {};
            class fortifyNearLogistics {};
        };
    };
};
