#include "..\..\Common\script_backpacks.hpp"

class CfgPatches {
    class solar_60th_uniform_ARC_Backpack {
        units[] = {"solar_60th_Backpack_ARC"};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_backpacks"};
    };
};

class CfgVehicles {
    // Wolfpack Studios
    class wps_backpacks_backpack_arc;

    // ARC: ARC Backpack (50 lb, keeps WPS's long-range radio)
    class solar_60th_Backpack_ARC: wps_backpacks_backpack_arc {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] ARC Backpack";
        LOAD_50LB;
    };
};

// ACE Arsenal Extended: the ARC category of "Clone Backpacks" (Common\config.cpp)
class XtdGearInfos {
    class CfgVehicles {
        class solar_60th_Backpack_ARC       { model = "solar_60th_Backpacks"; ARC = "ARC"; };
    };
};
