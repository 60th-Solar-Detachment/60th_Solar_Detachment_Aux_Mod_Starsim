#include "..\..\Common\script_vests.hpp"

class CfgPatches {
    class solar_60th_uniform_Airborne_Vest {
        units[] = {};
        weapons[] = {"solar_60th_Vest_Airborne3"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_vests"};
    };
};

// no thermal stage on any vest so they show on thermal
class CfgWeapons {
    // Wolfpack Studios
    class wps_vests_vest_Base;
    class wps_vests_vest_AirB3: wps_vests_vest_Base {
        class ItemInfo;
    };

    // Airborne, level 1
    class solar_60th_Vest_Airborne3: wps_vests_vest_AirB3 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Squad Bag";
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\data\thermal\AirborneVest3.rvmat"};
        VEST_INFO(LEVEL_1);
    };
};

// ACEAX: Airborne vests
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Vest_Airborne3  { model = "solar_60th_Vests"; Airborne = "SquadBag"; };
    };
};
