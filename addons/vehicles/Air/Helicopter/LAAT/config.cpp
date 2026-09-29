class CfgPatches {
    class solar_60th_vehicles_LAAT {
        units[] = {"solar_60th_LAAT_Mk1", "solar_60th_LAAT_Mk2", "solar_60th_LAAT_Mk2Lights"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_LAAT"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_LAAT_Mk1;
    class 3AS_LAAT_Mk2;
    class 3AS_LAAT_Mk2Lights;

    class solar_60th_LAAT_Mk1: 3AS_LAAT_Mk1 {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Helicopters";
        displayName = "[60th] LAAT/I Mk.1";
        crew = "solar_60th_Soldier_Airborne";
        typicalCargo[] = {"solar_60th_Soldier_Airborne"};
    };

    class solar_60th_LAAT_Mk2: 3AS_LAAT_Mk2 {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Helicopters";
        displayName = "[60th] LAAT/I Mk.2";
        crew = "solar_60th_Soldier_Airborne";
        typicalCargo[] = {"solar_60th_Soldier_Airborne"};
    };

    class solar_60th_LAAT_Mk2Lights: 3AS_LAAT_Mk2Lights {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Helicopters";
        displayName = "[60th] LAAT/I Mk.2 (Lamps)";
        crew = "solar_60th_Soldier_Airborne";
        typicalCargo[] = {"solar_60th_Soldier_Airborne"};
    };
};
