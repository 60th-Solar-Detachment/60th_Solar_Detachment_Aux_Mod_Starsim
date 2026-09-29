class CfgPatches {
    class solar_60th_equipment_Jetpack {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"cba_main", "ace_medical_engine", "JLTS_jumppacks"};
    };
};

// No fall damage while wearing a jumppack (any backpack with JLTS_isJumppack = 1, so the Airborne Jetpack too).
// JLTS has its own landing protection, but it only checks height every 0.1 s and kicks in under 3 m,
// so fast descents hit the ground before it turns on. This checks every frame and scales with fall speed.
class CfgFunctions {
    class solar_60th {
        class jetpack {
            file = "\z\solar_60th\addons\equipment\Jetpack\functions";
            class jetpackInit { postInit = 1; };
            class jetpackFallDamage {};
        };
    };
};
