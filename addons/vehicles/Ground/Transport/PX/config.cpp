class CfgPatches {
    class solar_60th_vehicles_PX {
        units[] = {"solar_60th_PX10_R3", "solar_60th_PX10"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_Rebel_Armor_PX10"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_PX10_REP_R3;
    class 3AS_PX10_REP_F;

    class solar_60th_PX10_R3: 3AS_PX10_REP_R3 {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Transport";
        displayName = "[60th] PX-10 Cav (R3)";
        crew = "solar_60th_Soldier_ARC";
        typicalCargo[] = {"solar_60th_Soldier_ARC"};
    };

    class solar_60th_PX10: 3AS_PX10_REP_F {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Transport";
        displayName = "[60th] PX-10 Cav";
        crew = "solar_60th_Soldier_ARC";
        typicalCargo[] = {"solar_60th_Soldier_ARC"};
    };
};
