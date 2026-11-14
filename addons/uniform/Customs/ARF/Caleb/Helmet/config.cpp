class CfgPatches {
    class solar_60th_uniform_Customs_Caleb_Helmet {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_ARF_Caleb"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Headgear_ARF"};
    };
};

class CfgWeapons {
    // 60th (ARF\Helmet)
    class solar_60th_Helmet_ARF;

    class solar_60th_Helmet_ARF_Caleb: solar_60th_Helmet_ARF {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARF Helmet (Caleb)";
        solar_60th_medScanner = 1; // Med Scanner squad medical HUD (equipment\Medical\Scanner)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\ARF\Caleb\Helmet\data\60th_helmet_arf_caleb_co.paa", // Helmet
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
        // Keeps the thermal material it had before the base ARF helmet moved to plastoid
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\ARF.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };
};

// ACE Arsenal Extended: "Custom Helmets" (Customs\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_ARF_Caleb       { model = "solar_60th_Helmets_Customs"; ARF = "Caleb"; };
    };
};
