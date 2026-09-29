class CfgPatches {
    class solar_60th_vehicles_AT_RT {
        units[] = {"solar_60th_ATRT", "solar_60th_ATRT_RotaryBlaster"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "ls_vehicles_atrt"};
    };
};

class CfgVehicles {
    // Legion Studios
    class ls_vehicle_atrt;
    class ls_vehicle_atrt_rotaryBlaster;

    class solar_60th_ATRT: ls_vehicle_atrt {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Transport";
        displayName = "[60th] AT-RT";
        ls_crew = "solar_60th_Soldier_ARF";
    };

    class solar_60th_ATRT_RotaryBlaster: ls_vehicle_atrt_rotaryBlaster {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Transport";
        displayName = "[60th] AT-RT (Rotary Blaster)";
        ls_crew = "solar_60th_Soldier_ARF";
    };
};
