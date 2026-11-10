class CfgPatches {
    class solar_60th_equipment_Jetpack {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"cba_main", "ace_medical_engine", "cjetpack_main"};
    };
};

// No fall damage while wearing a jetpack (any backpack with CJETPACK_isJetpack = 1, so every 60th jetpack).
// Covers someone dropping from height with the pack on, not just landings the jetpack system controls.
// This checks every frame and scales with fall speed.
class CfgFunctions {
    class solar_60th {
        class jetpack {
            file = "\z\solar_60th\addons\equipment\Jetpack\functions";
            class jetpackInit { postInit = 1; };
            class jetpackFallDamage {};
        };
    };
};
