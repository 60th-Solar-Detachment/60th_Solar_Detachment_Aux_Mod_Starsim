#include "..\..\Common\script_vests.hpp"

class CfgPatches {
    class solar_60th_uniform_ARF_Vest {
        units[] = {};
        weapons[] = {"solar_60th_Vest_Kama", "solar_60th_Vest_Modular"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_vests"};
    };
};

// Every vest uses WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
class CfgWeapons {
    // Wolfpack Studios
    class wps_vests_vest_Base;
    class wps_vests_vest_Kama2: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_modular: wps_vests_vest_Base {
        class ItemInfo;
    };

    // ARF, level 2, 30 lb: Kama and Modular
    class solar_60th_Vest_Kama: wps_vests_vest_Kama2 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Kama";
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\data\thermal\Kama.rvmat"};
        VEST_INFO_LOAD(LEVEL_2,"Supply300");
    };
    class solar_60th_Vest_Modular: wps_vests_vest_modular {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Modular Vest";
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\data\thermal\MWVest.rvmat"};
        VEST_INFO_LOAD(LEVEL_2,"Supply300");
    };
};

// ACE Arsenal Extended: the ARF category of "Vests" (Common\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Vest_Kama       { model = "solar_60th_Vests"; ARF = "Kama"; };
        class solar_60th_Vest_Modular    { model = "solar_60th_Vests"; ARF = "Modular"; };
    };
};
