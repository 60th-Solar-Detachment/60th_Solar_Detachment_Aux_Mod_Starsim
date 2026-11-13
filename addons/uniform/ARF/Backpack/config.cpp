#include "..\..\Common\script_backpacks.hpp"

class CfgPatches {
    class solar_60th_uniform_ARF_Backpack {
        units[] = {"solar_60th_Backpack_MiniLR", "solar_60th_Backpack_DemoLR", "solar_60th_Jetpack_JT12_ARF"};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_backpacks", "cjetpack_main", "solar_60th_uniform_Airborne_Backpack"};
    };
};

class CfgVehicles {
    // Wolfpack Studios
    class wps_backpacks_backpack_mini_lr;
    class wps_backpacks_backpack_backpackattch1lr;
    // 60th (Airborne\Backpack)
    class solar_60th_Jetpack_JT12;

    // ARF: Mini LR and ARF LR (150 lb, both keep WPS's long-range radio)
    class solar_60th_Backpack_MiniLR: wps_backpacks_backpack_mini_lr {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] Mini LR";
        LOAD_150LB;
    };
    class solar_60th_Backpack_DemoLR: wps_backpacks_backpack_backpackattch1lr {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] ARF LR";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\ARF\Backpack\data\60th_backpack_arf_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_backpack_demolr.rvmat"};
        LOAD_150LB;
    };
    // ARF: same pack (Billeted texture, long-range radio) with 150 lb capacity, like the ARF LR
    class solar_60th_Jetpack_JT12_ARF: solar_60th_Jetpack_JT12 {
        displayName = "[60th] JT-12 Jetpack (ARF)";
        maximumLoad = 1500; // 150 lb capacity
    };
};

// ACE Arsenal Extended: the ARF category of "Clone Backpacks" (Common\config.cpp)
class XtdGearInfos {
    class CfgVehicles {
        class solar_60th_Backpack_MiniLR    { model = "solar_60th_Backpacks"; ARF = "MiniLR"; };
        class solar_60th_Backpack_DemoLR    { model = "solar_60th_Backpacks"; ARF = "ARF_LR"; };
        class solar_60th_Jetpack_JT12_ARF   { model = "solar_60th_Backpacks"; ARF = "JT12_ARF"; };
    };
};
