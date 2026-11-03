class CfgPatches {
    class solar_60th_uniform_Customs_Atlas {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_ARC_Atlas"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Headgear_ARC"};
    };
};

// Atlas: ARC helmet with an orange visor and the Squad Lead Panel
class CfgWeapons {
    // 60th (Headgear\ARC)
    class solar_60th_Helmet_ARC;

    class solar_60th_Helmet_ARC_Atlas: solar_60th_Helmet_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Helmet (Atlas)";
        solar_60th_slPanel = 1; // Squad Lead Panel (equipment\SquadLead)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Atlas\data\60th_helmet_arc_atlas_co.paa",
            "\z\wps\addons\helmets\data\arc\ARCLight_co.paa",
            "#(argb,8,8,3)color(1,0.349,0,1,co)"
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ARC.rvmat",
            "\z\solar_60th\addons\uniform\data\thermal\ARCLight.rvmat",
            "\z\solar_60th\addons\uniform\Customs\Atlas\data\60th_visor_orange_atlas.rvmat"
        };
    };
};

// ACE Arsenal Extended: the ARC category of "Helmets"
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_ARC_Atlas { model = "solar_60th_Helmets"; ARC = "ARC_Atlas"; };
    };
};
