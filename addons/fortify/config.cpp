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

// ACE Fortify presets. Registered automatically at mission start unless the Auto-Enable setting is off (XEH_preInit,
// fn_fortifyInit). Otherwise pick it in the Fortify Framework module, type "#ace-fortify west solar_60th_republic -1"
// in chat as admin, or from script:
// [west, -1, ["solar_60th_republic"] call ace_fortify_fnc_getPlaceableSet] call ace_fortify_fnc_registerObjects;
// Everything costs 0, so use a budget of -1 (unlimited) to hide the "$0" in front of every item.
// The object list lives in objects.hpp so the preset and our build times/labels can't drift apart.
// On top of ACE: logistics categories only show (and only place) within logisticsRadius of a logistics vehicle
// (fn_fortifyAddActions, fn_fortifyCanDeploy), and each item builds in its own time instead of ACE's cost formula.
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
