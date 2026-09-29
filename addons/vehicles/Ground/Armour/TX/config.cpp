class CfgPatches {
    class solar_60th_vehicles_TX {
        units[] = {"solar_60th_TX130"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_SaberTank"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_Saber_M1;

    class solar_60th_TX130: 3AS_Saber_M1 {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Armour";
        displayName = "[60th] TX-130";
        crew = "solar_60th_Soldier_ARC";
        typicalCargo[] = {"solar_60th_Soldier_ARC"};
    };
};
