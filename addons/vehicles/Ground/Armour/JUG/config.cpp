class CfgPatches {
    class solar_60th_vehicles_JUG {
        units[] = {"solar_60th_Juggernaut"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_APC_Jug"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_Jug;

    class solar_60th_Juggernaut: 3AS_Jug {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_Armour";
        displayName = "[60th] HAVw A6 Juggernaut";
        crew = "solar_60th_Soldier_ARC";
        typicalCargo[] = {"solar_60th_Soldier_ARC"};
    };
};
