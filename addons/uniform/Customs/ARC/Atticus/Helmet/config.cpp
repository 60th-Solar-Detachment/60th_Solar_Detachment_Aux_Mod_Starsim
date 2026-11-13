class CfgPatches {
    class solar_60th_uniform_Customs_Atticus_Helmet {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_ARC_Atticus"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Headgear_ARC"};
    };
};

class CfgWeapons {
    // 60th (ARC\Helmet)
    class solar_60th_Helmet_ARC;

    class solar_60th_Helmet_ARC_Atticus: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Atticus)";
        solar_60th_mineDetector = 1; // Mine Detector HUD (equipment\Engineering\Detector)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\ARC\Atticus\Helmet\data\60th_helmet_arc_atticus_co.paa",
            "\z\wps\addons\helmets\data\arc\ARCLight_co.paa",
            "#(argb,8,8,3)color(0.09411765,0.08627451,0.1882353,1,co)"
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_arc.rvmat",
            "\z\solar_60th\addons\uniform\data\thermal\ARCLight.rvmat",
            "\z\solar_60th\addons\uniform\Customs\ARC\Atticus\Helmet\data\60th_visor_blue_atticus.rvmat"
        };
    };
};

// ACE Arsenal Extended: "Custom Helmets" (Customs\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_ARC_Atticus  { model = "solar_60th_Helmets_Customs"; ARC = "Atticus"; };
    };
};
