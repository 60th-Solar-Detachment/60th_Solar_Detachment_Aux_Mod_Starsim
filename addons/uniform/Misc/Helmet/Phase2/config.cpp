class CfgPatches {
    class solar_60th_uniform_Headgear_Phase2 {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Phase2_Base"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_helmets"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_helmets_helmet_phase2;

    // Texture variants inherit solar_60th_Helmet_Phase2: the Reservist helmets (Reservist\Helmet) and Dawn's (Customs\Airborne\Dawn)
    class solar_60th_Helmet_Phase2: wps_helmets_helmet_phase2 {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone Phase 2 Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every Phase 2 helmet inherits it
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\Phase2.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };

    // WPS texture until ours come in
    class solar_60th_Helmet_Phase2_Base: solar_60th_Helmet_Phase2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 Helmet (Base)";
    };
};

// ACE Arsenal Extended: the "Misc Helmets" entry (Common\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Phase2_Base { model = "solar_60th_Helmets_Misc"; Helmet = "Phase2"; };
    };
};
