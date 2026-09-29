class CfgPatches {
    class solar_60th_vehicles_V_Wing {
        units[] = {"solar_60th_VWing"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_Vwing"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_Vwing_base;

    class solar_60th_VWing: 3AS_Vwing_base {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Planes";
        displayName = "[60th] V-Wing Starfighter";
        crew = "solar_60th_Soldier_Airborne";
        typicalCargo[] = {"solar_60th_Soldier_Airborne"};
    };
};
