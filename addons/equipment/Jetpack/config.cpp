class CfgPatches {
    class solar_60th_equipment_Jetpack {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"cba_main", "ace_medical_engine", "cjetpack_main"};
    };
};

// No fall damage with a jetpack on (CJETPACK_isJetpack = 1), even if you're just falling with it
class CfgFunctions {
    class solar_60th {
        class jetpack {
            file = "\z\solar_60th\addons\equipment\Jetpack\functions";
            class jetpackInit { postInit = 1; };
            class jetpackFallDamage {};
        };
    };
};
