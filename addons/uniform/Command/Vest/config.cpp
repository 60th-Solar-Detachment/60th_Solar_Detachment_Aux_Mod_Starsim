#include "..\..\Common\script_vests.hpp"

class CfgPatches {
    class solar_60th_uniform_Command_Vest {
        units[] = {};
        weapons[] = {"solar_60th_Vest_Command"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_vests"};
    };
};

// Every vest uses WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
class CfgWeapons {
    // Wolfpack Studios
    class wps_vests_vest_Base;
    class wps_vests_vest_Pl2: wps_vests_vest_Base {
        class ItemInfo;
    };

    // Command, level 2
    class solar_60th_Vest_Command: wps_vests_vest_Pl2 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Command Pauldron";
        PAULDRON_MATERIALS;
        VEST_INFO(LEVEL_2);
    };
};

// ACE Arsenal Extended: the Command category of "Vests" (Common\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Vest_Command    { model = "solar_60th_Vests"; Command = "Command"; };
    };
};
