class CfgPatches {
    class solar_60th_equipment_Jetpack {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"cba_main", "ace_medical_engine", "jen_jetpacks_core"};
    };
};

// No fall damage while wearing a jetpack (any backpack with jen_jetpacks_core_isJetpack = 1, so all three Airborne packs).
// Jenna's Jetpacks only protects landings it controls, not someone dropping from height with the pack on.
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
