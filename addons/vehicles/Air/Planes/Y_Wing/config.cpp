class CfgPatches {
    class solar_60th_vehicles_Y_Wing {
        units[] = {"solar_60th_YWing"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_BTLB_Bomber"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_BTLB_Bomber_ShadowLeader;

    class solar_60th_YWing: 3AS_BTLB_Bomber_ShadowLeader {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Planes";
        displayName = "[60th] BTL-B Y-Wing";
        crew = "solar_60th_Soldier_Airborne";
        typicalCargo[] = {"solar_60th_Soldier_Airborne"};
    };
};
