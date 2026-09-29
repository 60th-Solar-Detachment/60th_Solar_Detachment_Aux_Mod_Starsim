class CfgPatches {
    class solar_60th_vehicles_Logistical {
        units[] = {"solar_60th_ITT_Logistic"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_ITT"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_ITT_Logistic;

    class solar_60th_ITT_Logistic: 3AS_ITT_Logistic {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Transport";
        displayName = "[60th] ITT (Logistics)";
        crew = "solar_60th_Soldier_ARC";
        typicalCargo[] = {"solar_60th_Soldier_ARC"};
    };
};
