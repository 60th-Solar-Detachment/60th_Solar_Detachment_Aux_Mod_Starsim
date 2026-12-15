#include "..\..\Common\script_backpacks.hpp"

class CfgPatches {
    class solar_60th_uniform_Airborne_Backpack {
        units[] = {"solar_60th_Jetpack_JT12", "solar_60th_Jetpack_JT12_Cadet", "solar_60th_Jetpack_JT12_BPR", "solar_60th_Jetpack_JT12_Engineer"};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"cjetpack_main"};
    };
};

class CfgVehicles {
    // WPS jetpacks have WPS's jumppack (anything with WPC_jumppack) which fights Centurios, so we copy the
    // model/texture onto the base backpack instead
    class B_Kitbag_rgr;

    // JT-12 model on the Centurios jetpack system, anything not set uses the Centurios CBA settings
    class solar_60th_Jetpack_JT12: B_Kitbag_rgr {
        scope = 2;
        author = "Caleb";
        RRI_BEACON;
        displayName = "[60th] JT-12 Jetpack (Billeted)";
        model = "\z\wps\addons\backpacks\Jetpack_Mandalorian.p3d";
        picture = "\z\wps\addons\backpacks\icons\IconMandalorianJumppack_co.paa";
        hiddenSelections[] = {"Camo1"};
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\Airborne\Backpack\data\60th_backpack_abn_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_jetpack_jt12.rvmat"};
        LOAD_50LB;
        TFAR_LR;
        CJETPACK_isJetpack = 1;
        // 195 km/h boost (default 150). Centurios caps at 55 m/s (~198) anyway so higher only changes the HUD
        CJETPACK_boostMax = 195;
        // 1000 tank (Centurios max), 90s to overheat, 90s to cool (default 60/60)
        CJETPACK_fuelCapacity = 1000;
        CJETPACK_heatTime = 90;
        CJETPACK_coolTime = 90;
        // Flames lined up in game with the Centurios Tune setting
        CJETPACK_nozzleCount = 2;
        CJETPACK_nozzleOffsetLeft[] = {0, -0.04, 0.05};
        CJETPACK_nozzleOffsetRight[] = {0, -0.02, 0.05};
        CJETPACK_flameScale = 1;
        // KND blocks jetpacks with multi-shot launchers (PLX-1) unless it's a heavy pack. no effect without KND
        knd_isHeavyJetpack = 1;
    };
    // Cadet: WPS texture, smaller tank + overheats faster (same ratios as the old Jenna values)
    class solar_60th_Jetpack_JT12_Cadet: solar_60th_Jetpack_JT12 {
        displayName = "[60th] JT-12 Jetpack (Cadet)";
        hiddenSelectionsTextures[] = {"\z\wps\addons\backpacks\data\airborne\jetpack_mandalorian_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\wps\addons\backpacks\data\airborne\jetpack_mandalorian.rvmat"}; // WPS's texture, WPS's material
        CJETPACK_fuelCapacity = 667;
        CJETPACK_heatTime = 71;
    };
    // Same pack with RRI's BPR backpack rocket
    class solar_60th_Jetpack_JT12_BPR: solar_60th_Jetpack_JT12 {
        displayName = "[60th] JT-12 Jetpack (BPR)";
        rri_bpr_hasBPR = 1;
    };
    // Engineer: 200 lb like the engineer backpack
    class solar_60th_Jetpack_JT12_Engineer: solar_60th_Jetpack_JT12 {
        displayName = "[60th] JT-12 Jetpack (Engineer)";
        maximumLoad = 2000; // 200 lb capacity
    };
};

// ACEAX: jetpacks
class XtdGearInfos {
    class CfgVehicles {
        class solar_60th_Jetpack_JT12       { model = "solar_60th_Backpacks"; Jetpacks = "JT12"; };
        class solar_60th_Jetpack_JT12_Cadet { model = "solar_60th_Backpacks"; Jetpacks = "JT12_Cadet"; };
        class solar_60th_Jetpack_JT12_BPR   { model = "solar_60th_Backpacks"; Jetpacks = "JT12_BPR"; };
        class solar_60th_Jetpack_JT12_Engineer { model = "solar_60th_Backpacks"; Jetpacks = "JT12_Engineer"; };
    };
};
