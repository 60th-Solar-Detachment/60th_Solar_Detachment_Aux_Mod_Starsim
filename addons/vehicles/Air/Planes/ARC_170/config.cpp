class CfgPatches {
    class solar_60th_vehicles_ARC_170 {
        units[] = {"solar_60th_ARC170"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_ARC_170"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_ARC_170_Orange;

    class solar_60th_ARC170: 3AS_ARC_170_Orange {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Planes";
        displayName = "[60th] ARC-170";
        crew = "solar_60th_Soldier_Airborne";
        typicalCargo[] = {"solar_60th_Soldier_Airborne"};
    };
};
