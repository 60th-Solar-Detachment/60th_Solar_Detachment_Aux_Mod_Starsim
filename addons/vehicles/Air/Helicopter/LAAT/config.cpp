class CfgPatches {
    class solar_60th_vehicles_LAAT {
        units[] = {"solar_60th_LAAT_Mk2", "solar_60th_LAAT_Mk2Lights"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_vehicles", "3AS_LAAT"};
    };
};

class CfgVehicles {
    // 3AS
    class 3AS_LAAT_Mk2;
    class 3AS_LAAT_Mk2Lights;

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
        hiddenSelections[] = {"camo", "camo1", "camo2", "camo3", "camo4"};
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\vehicles\Air\Helicopter\LAAT\data\60th_laat_hull_co.paa",
            "\z\solar_60th\addons\vehicles\Air\Helicopter\LAAT\data\60th_laat_wings_co.paa",
            "\3AS\3AS_Laat\LAATI\data\Weapons_CO.paa",
            "\3AS\3AS_Laat\LAATI\data\Weapon_Details_CO.paa",
            "\3AS\3AS_Laat\LAATI\data\Interior_CO.paa"
        };
        class TextureSources {};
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
        hiddenSelections[] = {"camo", "camo1", "camo2", "camo3", "camo4"};
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\vehicles\Air\Helicopter\LAAT\data\60th_laat_hull_co.paa",
            "\z\solar_60th\addons\vehicles\Air\Helicopter\LAAT\data\60th_laat_wings_co.paa",
            "\3AS\3AS_Laat\LAATI\data\Weapons_CO.paa",
            "\3AS\3AS_Laat\LAATI\data\Weapon_Details_CO.paa",
            "\3AS\3AS_Laat\LAATI\data\Interior_CO.paa"
        };
        class TextureSources {};
    };
};
