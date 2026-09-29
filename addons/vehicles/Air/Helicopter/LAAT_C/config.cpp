class CfgPatches {
    class solar_60th_vehicles_LAAT_C {
        units[] = {"solar_60th_LAATC"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_LAAT_Cargo"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_LAATC;

    class solar_60th_LAATC: 3AS_LAATC {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Helicopters";
        displayName = "[60th] LAAT/C";
        crew = "solar_60th_Soldier_Airborne";
        typicalCargo[] = {"solar_60th_Soldier_Airborne"};
    };
};
