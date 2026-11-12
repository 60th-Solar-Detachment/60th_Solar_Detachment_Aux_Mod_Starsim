class CfgPatches {
    class solar_60th_uniform_Customs_Dawn_Backpack {
        units[] = {"solar_60th_Jetpack_Dawn"};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"cjetpack_main", "solar_60th_uniform_Airborne_Backpack"};
    };
};

class CfgVehicles {
    // 60th (Airborne\Backpack)
    class solar_60th_Jetpack_JT12;

    // Dawn: WPS Cody jetpack model, same flight as Billeted
    class solar_60th_Jetpack_Dawn: solar_60th_Jetpack_JT12 {
        displayName = "[60th] Dawn's Jetpack";
        model = "\z\wps\addons\backpacks\Jetpack_Cody.p3d";
        picture = "\z\wps\addons\backpacks\icons\IconCodyJumppack_co.paa";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\Customs\Airborne\Dawn\Backpack\data\60th_backpack_abn_dawn_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_jetpack_cody.rvmat"};
        // One centre nozzle on the Cody pack
        CJETPACK_nozzleCount = 1;
        CJETPACK_nozzleOffsetLeft[] = {0.005, -0.02, 0.07};
    };
};

// ACE Arsenal Extended: the Jetpacks category of the regular "Clone Backpacks" entry (Common\config.cpp)
class XtdGearInfos {
    class CfgVehicles {
        class solar_60th_Jetpack_Dawn       { model = "solar_60th_Backpacks"; Jetpacks = "Dawn"; };
    };
};
