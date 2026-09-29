class CfgPatches {
    class solar_60th_vehicles_LAAT_LE {
        units[] = {"solar_60th_LAAT_LE"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_LAAT_LE"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_Patrol_LAAT_Republic;

    class solar_60th_LAAT_LE: 3AS_Patrol_LAAT_Republic {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Helicopters";
        displayName = "[60th] LAAT/LE";
        crew = "solar_60th_Soldier_Airborne";
        typicalCargo[] = {"solar_60th_Soldier_Airborne"};
    };
};
