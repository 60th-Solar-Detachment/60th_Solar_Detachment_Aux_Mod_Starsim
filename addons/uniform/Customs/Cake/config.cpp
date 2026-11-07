class CfgPatches {
    class solar_60th_uniform_Customs_Cake {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Airborne_Cake"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Headgear_Airborne"};
    };
};

// Cake: Airborne helmet
class CfgWeapons {
    // 60th (Headgear\Airborne)
    class solar_60th_Helmet_Airborne;

    class solar_60th_Helmet_Airborne_Cake: solar_60th_Helmet_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Cake)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Cake\data\60th_helmet_abn_cake_co.paa", // Helmet
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_airborne.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };
};

// ACE Arsenal Extended: the Customs category of "Helmets"
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Airborne_Cake { model = "solar_60th_Helmets"; Customs = "Cake"; };
    };
};
