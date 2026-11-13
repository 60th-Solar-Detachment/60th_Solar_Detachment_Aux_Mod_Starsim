#include "..\..\Common\script_backpacks.hpp"

class CfgPatches {
    class solar_60th_uniform_Universal_Backpack {
        units[] = {"solar_60th_Backpack_Engineer", "solar_60th_Backpack_Trooper", "solar_60th_Backpack_TrooperLR", "solar_60th_Backpack_Base"};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_backpacks"};
    };
};

class CfgVehicles {
    // Wolfpack Studios
    class wps_backpacks_backpack_engineer;
    class wps_backpacks_backpack_trooper;
    class wps_backpacks_backpack_trooper_lr;
    class wps_backpacks_backpack_backpackattch3;

    // Universal: Engineer Backpack (200 lb, long-range radio), CT Backpack, CT LR Backpack and Base Backpack (50 lb)
    class solar_60th_Backpack_Engineer: wps_backpacks_backpack_engineer {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] Engineer Backpack";
        LOAD_200LB;
        TFAR_LR;
    };
    // CT Backpack has no radio, CT LR Backpack keeps WPS's long-range radio
    class solar_60th_Backpack_Trooper: wps_backpacks_backpack_trooper {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] CT Backpack";
        LOAD_50LB;
    };
    class solar_60th_Backpack_TrooperLR: wps_backpacks_backpack_trooper_lr {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] CT LR Backpack";
        LOAD_50LB;
    };
    // WPS's Type-G1 (Utility) pack
    class solar_60th_Backpack_Base: wps_backpacks_backpack_backpackattch3 {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] Base Backpack";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\Universal\Backpack\data\60th_backpack_base_co.paa"};
        LOAD_50LB;
    };
};

// ACE Arsenal Extended: the Universal category of "Clone Backpacks" (Common\config.cpp)
class XtdGearInfos {
    class CfgVehicles {
        class solar_60th_Backpack_Engineer  { model = "solar_60th_Backpacks"; Universal = "Engineer"; };
        class solar_60th_Backpack_Trooper   { model = "solar_60th_Backpacks"; Universal = "CT"; };
        class solar_60th_Backpack_TrooperLR { model = "solar_60th_Backpacks"; Universal = "CT_LR"; };
        class solar_60th_Backpack_Base      { model = "solar_60th_Backpacks"; Universal = "Base"; };
    };
};
