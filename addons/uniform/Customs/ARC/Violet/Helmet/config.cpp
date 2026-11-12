class CfgPatches {
    class solar_60th_uniform_Customs_Violet_Helmet {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_ARC_Violet"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Headgear_ARC"};
    };
};

class CfgWeapons {
    // 60th (ARC\Helmet)
    class solar_60th_Helmet_ARC;

    class solar_60th_Helmet_ARC_Violet: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Violet)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\ARC\Violet\Helmet\data\60th_helmet_arc_violet_co.paa", // Helmet
            "\z\wps\addons\helmets\data\arc\ARCLight_co.paa", // Light
            "#(argb,8,8,3)color(0.25882354,0.074509807,0.44313726,1,co)" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_arc.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\ARCLight.rvmat", // Light
            "\z\solar_60th\addons\uniform\Customs\ARC\Violet\Helmet\data\60th_visor_purple_violet.rvmat" // Visor
        };
    };
};

// ACE Arsenal Extended: "Custom Helmets" (Customs\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_ARC_Violet  { model = "solar_60th_Helmets_Customs"; ARC = "Violet"; };
    };
};
