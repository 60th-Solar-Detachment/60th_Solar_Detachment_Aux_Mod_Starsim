class CfgPatches {
    class solar_60th_vehicles_LAS {
        units[] = {"solar_60th_LAS_Z6", "solar_60th_LAS"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_Republic_Heli_LAS"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_Rep_LAS_Z6_F;
    class 3AS_Rep_LAS_F;

    class solar_60th_LAS_Z6: 3AS_Rep_LAS_Z6_F {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Helicopters";
        displayName = "[60th] LAS-1A";
        crew = "solar_60th_Soldier_Airborne";
        typicalCargo[] = {"solar_60th_Soldier_Airborne"};
    };

    class solar_60th_LAS: 3AS_Rep_LAS_F {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Helicopters";
        displayName = "[60th] LAS-1";
        crew = "solar_60th_Soldier_Airborne";
        typicalCargo[] = {"solar_60th_Soldier_Airborne"};
    };
};
