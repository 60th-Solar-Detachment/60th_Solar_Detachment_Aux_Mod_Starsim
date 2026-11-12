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
    // The WPS jetpacks carry WPS's own jumppack (any class with WPC_jumppack in it, inherited or not), which would
    // fight Centurios'. So ours copy their model and texture onto the plain backpack they're built on instead
    class B_Kitbag_rgr;

    // Billeted: JT-12 (WPS Mandalorian jetpack model) on the Centurios Jetpack System. Flight values not set here
    // come from the Centurios CBA settings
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
        // Top (boost) speed 195 km/h, Centurios default 150. Every pack below inherits it. Centurios caps all
        // flight at 55 m/s (~198 km/h) in its own code, so anything higher only shows on the HUD
        CJETPACK_boostMax = 195;
        // Tank 1000 (the Centurios maximum), 90 s of use before overheating and 90 s to cool (default 60 and 60)
        CJETPACK_fuelCapacity = 1000;
        CJETPACK_heatTime = 90;
        CJETPACK_coolTime = 90;
        // Flames lined up in game with the Centurios Tune setting
        CJETPACK_nozzleCount = 2;
        CJETPACK_nozzleOffsetLeft[] = {0, -0.04, 0.05};
        CJETPACK_nozzleOffsetRight[] = {0, -0.02, 0.05};
        CJETPACK_flameScale = 1;
        // House Kandosii Aux Mod blocks jetpacks while carrying a launcher whose magazines hold more than one shot
        // (the PLX-1) unless the pack is a heavy one. Does nothing without KND
        knd_isHeavyJetpack = 1;
    };
    // Cadet: JT-12 in WPS's texture with a smaller tank and less time before overheating (same 2:3 fuel and
    // 1.5:1.9 heat ratio to Billeted as the old Jenna values)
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
    // Engineer: same pack with 200 lb capacity, like the Engineer Backpack
    class solar_60th_Jetpack_JT12_Engineer: solar_60th_Jetpack_JT12 {
        displayName = "[60th] JT-12 Jetpack (Engineer)";
        maximumLoad = 2000; // 200 lb capacity
    };
};

// ACE Arsenal Extended: the Jetpacks category of "Clone Backpacks" (Common\config.cpp)
class XtdGearInfos {
    class CfgVehicles {
        class solar_60th_Jetpack_JT12       { model = "solar_60th_Backpacks"; Jetpacks = "JT12"; };
        class solar_60th_Jetpack_JT12_Cadet { model = "solar_60th_Backpacks"; Jetpacks = "JT12_Cadet"; };
        class solar_60th_Jetpack_JT12_BPR   { model = "solar_60th_Backpacks"; Jetpacks = "JT12_BPR"; };
        class solar_60th_Jetpack_JT12_Engineer { model = "solar_60th_Backpacks"; Jetpacks = "JT12_Engineer"; };
    };
};
