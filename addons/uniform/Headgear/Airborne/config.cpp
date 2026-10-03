class CfgPatches {
    class solar_60th_uniform_Headgear_Airborne {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Airborne_Base", "solar_60th_Helmet_Airborne_Dawn", "solar_60th_Helmet_Airborne_Medic", "solar_60th_Helmet_Airborne_Engineer"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_helmets", "solar_60th_uniform_Headgear_Phase2"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_helmets_helmet_airborne;
    // 60th Phase 2 helmet (Headgear\Phase2), for Dawn's
    class solar_60th_Helmet_Phase2;

    // Texture variants go below, inheriting solar_60th_Helmet_Airborne
    class solar_60th_Helmet_Airborne: wps_helmets_helmet_airborne {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone Airborne Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every Airborne helmet inherits it
        solar_60th_hud_notify[] = {"airborne"}; // HUD Notifications panel rows: airborne condition set on the Squad Lead Panel
    };

    class solar_60th_Helmet_Airborne_Base: solar_60th_Helmet_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Base)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_abn_base_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };
    // Dawn's custom: the 60th Phase 2 helmet (HUD and helmet cam) in Dawn's texture, plus the Airborne extras
    class solar_60th_Helmet_Airborne_Dawn: solar_60th_Helmet_Phase2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Dawn)";
        solar_60th_hud_notify[] = {"airborne"}; // HUD Notifications panel rows: airborne condition set on the Squad Lead Panel
        solar_60th_slPanel = 1; // Squad Lead Panel (equipment\SquadLead)
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_phase2_dawn_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };
    class solar_60th_Helmet_Airborne_Medic: solar_60th_Helmet_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Medic)";
        solar_60th_medScanner = 1; // Med Scanner squad medical HUD (equipment\Medical\Scanner)
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_abn_medic_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };
    class solar_60th_Helmet_Airborne_Engineer: solar_60th_Helmet_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Engineer)";
        solar_60th_mineDetector = 1; // Mine Detector HUD (equipment\Engineering\Detector)
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_abn_engineer_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };
};

// ACE Arsenal Extended: one "Helmets" entry for every helmet (Headgear\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Airborne_Base { model = "solar_60th_Helmets"; Airborne = "Airborne"; };
        class solar_60th_Helmet_Airborne_Dawn { model = "solar_60th_Helmets"; Airborne = "Dawn"; };
        class solar_60th_Helmet_Airborne_Medic { model = "solar_60th_Helmets"; Airborne = "Medic"; };
        class solar_60th_Helmet_Airborne_Engineer { model = "solar_60th_Helmets"; Airborne = "ABN_Engineer"; };    };
};
