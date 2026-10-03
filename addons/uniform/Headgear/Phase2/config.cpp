class CfgPatches {
    class solar_60th_uniform_Headgear_Phase2 {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Phase2_Base", "solar_60th_Helmet_Reservist_Base", "solar_60th_Helmet_Reservist_Medic", "solar_60th_Helmet_Reservist_Engineer", "solar_60th_Helmet_Reservist_NCO"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_helmets"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_helmets_helmet_phase2;

    // Texture variants go below, inheriting solar_60th_Helmet_Phase2
    class solar_60th_Helmet_Phase2: wps_helmets_helmet_phase2 {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone Phase 2 Helmet";
        solar_60th_hud = 1; // 60th HUD (equipment\HUD), every Phase 2 helmet inherits it
    };

    // WPS texture until ours come in
    class solar_60th_Helmet_Phase2_Base: solar_60th_Helmet_Phase2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 Helmet (Base)";
    };

    // Reservist helmets: our helmet texture, WPS's visor
    class solar_60th_Helmet_Reservist_Base: solar_60th_Helmet_Phase2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Reservist Helmet (Base)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_res_base_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };
    class solar_60th_Helmet_Reservist_Medic: solar_60th_Helmet_Phase2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Reservist Helmet (Medic)";
        solar_60th_medScanner = 1; // Med Scanner squad medical HUD (equipment\Medical\Scanner)
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_res_medic_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };
    class solar_60th_Helmet_Reservist_Engineer: solar_60th_Helmet_Phase2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Reservist Helmet (Engineer)";
        solar_60th_mineDetector = 1; // Mine Detector HUD (equipment\Engineering\Detector)
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_res_engineer_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };
    class solar_60th_Helmet_Reservist_NCO: solar_60th_Helmet_Phase2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Reservist Helmet (NCO)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\60_helmet_res_nco_co.paa", "\z\wps\addons\helmets\data\visor\visor_co.paa"};
    };
};

// ACE Arsenal Extended: one "Helmets" entry for every helmet (Headgear\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Phase2_Base { model = "solar_60th_Helmets"; Misc = "Phase2"; };
        class solar_60th_Helmet_Reservist_Base { model = "solar_60th_Helmets"; Reservist = "RES_Base"; };
        class solar_60th_Helmet_Reservist_Medic { model = "solar_60th_Helmets"; Reservist = "RES_Medic"; };
        class solar_60th_Helmet_Reservist_Engineer { model = "solar_60th_Helmets"; Reservist = "RES_Engineer"; };
        class solar_60th_Helmet_Reservist_NCO { model = "solar_60th_Helmets"; Reservist = "RES_NCO"; };
    };
};
