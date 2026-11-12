#include "..\..\Common\script_vests.hpp"

class CfgPatches {
    class solar_60th_uniform_Universal_Vest {
        units[] = {};
        weapons[] = {"solar_60th_Vest_SquadLead", "solar_60th_Vest_Suspenders", "solar_60th_Vest_Airborne1", "solar_60th_Vest_ARF"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_vests"};
    };
};

// Every vest uses WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
class CfgWeapons {
    // Wolfpack Studios
    class wps_vests_vest_Base;
    class wps_vests_vest_Sl: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_Suspenders: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_AirB1: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_Arf: wps_vests_vest_Base {
        class ItemInfo;
    };

    // Universal, level 2: SL Vest, Suspenders, Vest 1 and Pouches
    class solar_60th_Vest_SquadLead: wps_vests_vest_Sl {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] SL Vest";
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\TeamLeadVest.rvmat", // Vest
            "\z\solar_60th\addons\uniform\data\thermal\Kama.rvmat" // Kama
        };
        VEST_INFO(LEVEL_2);
    };
    class solar_60th_Vest_Suspenders: wps_vests_vest_Suspenders {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Suspenders";
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\data\thermal\Harness1.rvmat"};
        VEST_INFO(LEVEL_2);
    };
    class solar_60th_Vest_Airborne1: wps_vests_vest_AirB1 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Vest 1";
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\data\thermal\AirborneVest.rvmat"};
        VEST_INFO(LEVEL_2);
    };
    class solar_60th_Vest_ARF: wps_vests_vest_Arf {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Pouches";
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\data\thermal\ARFVest.rvmat"};
        VEST_INFO(LEVEL_2);
    };
};

// ACE Arsenal Extended: the Universal category of "Vests" (Common\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Vest_SquadLead  { model = "solar_60th_Vests"; Universal = "SL"; };
        class solar_60th_Vest_Suspenders { model = "solar_60th_Vests"; Universal = "Suspenders"; };
        class solar_60th_Vest_Airborne1  { model = "solar_60th_Vests"; Universal = "Vest1"; };
        class solar_60th_Vest_ARF        { model = "solar_60th_Vests"; Universal = "Pouches"; };
    };
};
