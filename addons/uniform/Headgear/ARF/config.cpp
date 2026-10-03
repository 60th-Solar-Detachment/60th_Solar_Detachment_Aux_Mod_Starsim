class CfgPatches {
    class solar_60th_uniform_Headgear_ARF {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_ARF_Base"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_helmets"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_helmets_helmet_arf;

    // Texture variants go below, inheriting solar_60th_Helmet_ARF
    class solar_60th_Helmet_ARF: wps_helmets_helmet_arf {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone ARF Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every ARF helmet inherits it
    };

    // WPS texture until ours come in
    class solar_60th_Helmet_ARF_Base: solar_60th_Helmet_ARF {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARF Helmet (Base)";
    };
};

// ACE Arsenal Extended: one "Helmets" entry for every helmet (Headgear\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_ARF_Base { model = "solar_60th_Helmets"; ARF = "ARF"; };
    };
};
