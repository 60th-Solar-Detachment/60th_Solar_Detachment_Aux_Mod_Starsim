class CfgPatches {
    class solar_60th_vehicles_Speeder {
        units[] = {"solar_60th_BARC", "solar_60th_BARC_SideCar", "solar_60th_ISP", "solar_60th_ISP_Transport"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_LightVics_Barc", "3AS_ISP"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_Barc_212;
    class 3AS_BarcSideCar_212;
    class 3AS_ISP;
    class 3AS_ISP_Transport;

    class solar_60th_BARC: 3AS_Barc_212 {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Transport";
        displayName = "[60th] BARC Speeder";
        crew = "solar_60th_Soldier_ARF";
        typicalCargo[] = {"solar_60th_Soldier_ARF"};
    };

    class solar_60th_BARC_SideCar: 3AS_BarcSideCar_212 {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Transport";
        displayName = "[60th] BARC Speeder (Sidecar)";
        crew = "solar_60th_Soldier_ARF";
        typicalCargo[] = {"solar_60th_Soldier_ARF"};
    };

    class solar_60th_ISP: 3AS_ISP {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Transport";
        displayName = "[60th] Swamp Speeder";
        crew = "solar_60th_Soldier_ARF";
        typicalCargo[] = {"solar_60th_Soldier_ARF"};
    };

    class solar_60th_ISP_Transport: 3AS_ISP_Transport {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Transport";
        displayName = "[60th] Swamp Speeder (Transport)";
        crew = "solar_60th_Soldier_ARF";
        typicalCargo[] = {"solar_60th_Soldier_ARF"};
    };
};
