class CfgPatches {
    class solar_60th_equipment_Visor {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"cba_main"};
    };
};

// Night visor: a helmet can have a second version for night vision and thermals, e.g. a green glowing visor.
// While you look through night vision or thermals you wear the night version, and the day one comes back when you
// switch back. The swap is a normal headgear change, so everyone sees it.
//   Day helmet:   solar_60th_visorNight = "<night version class>";
//   Night version: solar_60th_visorDay = "<day helmet class>";
class CfgFunctions {
    class solar_60th {
        class visor {
            file = "\z\solar_60th\addons\equipment\Visor\functions";
            class visorInit { postInit = 1; };
        };
    };
};
