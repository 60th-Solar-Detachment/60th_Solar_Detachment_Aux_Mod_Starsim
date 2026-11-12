class CfgPatches {
    class solar_60th_uniform_Customs_Cake_Helmet {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Airborne_Cake"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Headgear_Airborne"};
    };
};

class CfgWeapons {
    // 60th (Airborne\Helmet)
    class solar_60th_Helmet_Airborne;

    class solar_60th_Helmet_Airborne_Cake: solar_60th_Helmet_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Cake)";
        solar_60th_mineDetector = 1; // Mine Detector HUD (equipment\Engineering\Detector)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Airborne\Cake\Helmet\data\60th_helmet_abn_cake_co.paa", // Helmet
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_airborne.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };
};

// ACE Arsenal Extended: "Custom Helmets" (Customs\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Airborne_Cake  { model = "solar_60th_Helmets_Customs"; Airborne = "Cake"; };
    };
};
