#include "..\..\Common\script_vests.hpp"

class CfgPatches {
    class solar_60th_uniform_ARC_Vest {
        units[] = {};
        weapons[] = {"solar_60th_Vest_ARC"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_vests"};
    };
};

// Every vest uses WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
class CfgWeapons {
    // Wolfpack Studios
    class wps_vests_vest_Base;
    class wps_vests_vest_Arc: wps_vests_vest_Base {
        class ItemInfo;
    };

    // ARC, level 3. Wearing it gives the wrist rocket (equipment\WristRockets)
    class solar_60th_Vest_ARC: wps_vests_vest_Arc {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] ARC Vest";
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\ARCVestTop.rvmat", // Top
            "\z\solar_60th\addons\uniform\data\thermal\ARCVestBottom.rvmat" // Bottom
        };
        VEST_INFO(LEVEL_3);
    };
};

// ACE Arsenal Extended: the ARC category of "Vests" (Common\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Vest_ARC        { model = "solar_60th_Vests"; ARC = "Plating"; };
    };
};
