class CfgPatches {
    class solar_60th_vehicles_AT_TE {
        units[] = {"solar_60th_ATTE"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_ATTE"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_ATTE_Base;

    class solar_60th_ATTE: 3AS_ATTE_Base {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Armour";
        displayName = "[60th] AT-TE";
        crew = "solar_60th_Soldier_ARC";
        typicalCargo[] = {"solar_60th_Soldier_ARC"};
    };
};
