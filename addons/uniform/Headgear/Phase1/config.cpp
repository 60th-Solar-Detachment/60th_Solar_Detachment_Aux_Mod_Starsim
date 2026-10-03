class CfgPatches {
    class solar_60th_uniform_Headgear_Phase1 {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Phase1_Base"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_helmets"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_helmets_helmet_phase1;

    // Texture variants go below, inheriting solar_60th_Helmet_Phase1
    class solar_60th_Helmet_Phase1: wps_helmets_helmet_phase1 {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone Phase 1 Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every Phase 1 helmet inherits it
    };

    // WPS texture until ours come in
    class solar_60th_Helmet_Phase1_Base: solar_60th_Helmet_Phase1 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 1 Helmet (Base)";
    };
};

// ACE Arsenal Extended: one "Helmets" entry for every helmet (Headgear\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Phase1_Base { model = "solar_60th_Helmets"; Misc = "Phase1"; };
    };
};
