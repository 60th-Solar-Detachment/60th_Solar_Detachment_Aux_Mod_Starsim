class CfgPatches {
    class solar_60th_uniform_Customs_Dawn_Helmet {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_Airborne_Dawn"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Headgear_Phase2"};
    };
};

class CfgWeapons {
    // 60th (Misc\Helmet\Phase2)
    class solar_60th_Helmet_Phase2;

    // The 60th Phase 2 helmet (HUD and helmet cam) in Dawn's texture, plus the Airborne extras
    class solar_60th_Helmet_Airborne_Dawn: solar_60th_Helmet_Phase2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Helmet (Dawn)";
        solar_60th_hud_notify[] = {"airborne"}; // HUD Notifications panel rows: airborne condition set on the Squad Lead Panel
        solar_60th_slPanel = 1; // Squad Lead Panel (equipment\SquadLead)
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Airborne\Dawn\Helmet\data\60th_helmet_phase2_dawn_co.paa", // Helmet
            "\z\wps\addons\helmets\data\visor\visor_co.paa" // Visor
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_helmet_phase2.rvmat", // Helmet
            "\z\solar_60th\addons\uniform\data\thermal\visor.rvmat" // Visor
        };
    };
};

// ACE Arsenal Extended: "Custom Helmets" (Customs\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_Airborne_Dawn  { model = "solar_60th_Helmets_Customs"; Airborne = "Dawn"; };
    };
};
