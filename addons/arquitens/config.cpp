class CfgPatches {
    class solar_60th_arquitens {
        name = "Arquitens Command Ship";
        author = "60th Aux Team";
        units[] = {"solar_60th_arquitens"};
        weapons[] = {};
        requiredVersion = 2.8;
        requiredAddons[] = {"solar_60th_main", "A3_Structures_F"};
    };
};

class CfgEditorCategories {
    class solar_60th_ships {
        displayName = "60th Solar Detachment - Ships";
    };
};

class CfgVehicles {
    class Static;

    class solar_60th_arquitens: Static {
        scope = 2;
        scopeCurator = 2;
        displayName = "Arquitens Command Ship";
        author = "60th Aux Team";
        editorCategory = "solar_60th_ships";
        model = "\z\solar_60th\addons\arquitens\60th_Arquitens.p3d";
        // camo1-5 selections (model.cfg), each with its own colour, normal and specular maps (data\camoN)
        hiddenSelections[] = {"camo1", "camo2", "camo3", "camo4", "camo5"};
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\arquitens\data\camo1\camo1_co.paa",
            "\z\solar_60th\addons\arquitens\data\camo2\camo2_co.paa",
            "\z\solar_60th\addons\arquitens\data\camo3\camo3_co.paa",
            "\z\solar_60th\addons\arquitens\data\camo4\camo4_co.paa",
            "\z\solar_60th\addons\arquitens\data\camo5\camo5_co.paa"
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\arquitens\data\camo1\camo1.rvmat",
            "\z\solar_60th\addons\arquitens\data\camo2\camo2.rvmat",
            "\z\solar_60th\addons\arquitens\data\camo3\camo3.rvmat",
            "\z\solar_60th\addons\arquitens\data\camo4\camo4.rvmat",
            "\z\solar_60th\addons\arquitens\data\camo5\camo5.rvmat"
        };

        destType = "DestructNo";
        armor = 1000000;
        class EventHandlers {
            init = "params ['_ship']; _ship allowDamage false;";
        };
    };
};
