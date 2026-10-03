class CfgPatches {
    class solar_60th_uniform_Headgear_Pilot {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Pilot_Base"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_helmets"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_helmets_helmet_p2_pilot;

    // Texture variants go below, inheriting solar_60th_Helmet_Pilot
    class solar_60th_Helmet_Pilot: wps_helmets_helmet_p2_pilot {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone Pilot Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every Pilot helmet inherits it
    };

    // WPS texture until ours come in
    class solar_60th_Helmet_Pilot_Base: solar_60th_Helmet_Pilot {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Pilot Helmet (Base)";
    };
};

// ACE Arsenal Extended: one "Helmets" entry for every helmet (Headgear\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Pilot_Base { model = "solar_60th_Helmets"; Misc = "Pilot"; };
    };
};
