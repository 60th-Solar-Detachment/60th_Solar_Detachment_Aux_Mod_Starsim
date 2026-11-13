#include "..\..\Common\script_vests.hpp"

class CfgPatches {
    class solar_60th_uniform_Pilot_Vest {
        units[] = {};
        weapons[] = {"solar_60th_Vest_Pilot_Harness"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_vests"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_vests_vest_Base;
    class wps_vests_vest_Harness: wps_vests_vest_Base {
        class ItemInfo;
    };

    // Pilot, level 2: Harness. WPS's textures
    class solar_60th_Vest_Pilot_Harness: wps_vests_vest_Harness {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Pilot Harness";
        VEST_INFO(LEVEL_2);
    };
};

// ACE Arsenal Extended: one "Vests" entry for every vest (Common\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Vest_Pilot_Harness { model = "solar_60th_Vests"; Pilot = "Harness"; };
    };
};
