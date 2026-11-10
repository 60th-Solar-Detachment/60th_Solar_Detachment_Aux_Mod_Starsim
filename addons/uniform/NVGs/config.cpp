class CfgPatches {
    class solar_60th_uniform_NVGs {
        units[] = {};
        weapons[] = {
            "solar_60th_NVG_Chip",
            "solar_60th_NVG_P2Visor",
            "solar_60th_NVG_Rangefinder",
            "solar_60th_NVG_HeavyVisor1",
            "solar_60th_NVG_HeavyVisor2"
        };
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_attachments"};
    };
};

// No goggle overlay or ACE night vision border
#define NO_OVERLAY \
    modelOptics = ""; \
    ace_nightvision_border = ""

// Night vision and thermal (white hot only) on every NVG
#define NVG_THERMAL \
    visionMode[] = {"Normal", "NVG", "TI"}; \
    thermalMode[] = {0}

class CfgWeapons {
    // Wolfpack Studios
    class WPS_NVGChip;
    class WPS_NVGGoggles;
    class WPS_Equipment_Rangefinder_Arc;
    class wps_attachments_nvg_commandvisor_1;
    class wps_attachments_nvg_commandvisor_2;

    // No model on the helmet
    class solar_60th_NVG_Chip: WPS_NVGChip {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] NVG Chip";
        NO_OVERLAY;
        NVG_THERMAL;
    };
    class solar_60th_NVG_P2Visor: WPS_NVGGoggles {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] P2 NVG Visor";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\NVGs\data\60th_nvg_base_co.paa", "\z\wps\addons\attachments\data\nvg\NVGGogglesLight_co.paa"}; // Visor, Light
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_nvg_p1.rvmat", "\z\wps\addons\attachments\data\nvg\NVGGogglesLight.rvmat"};
        NO_OVERLAY;
        NVG_THERMAL;
    };
    class solar_60th_NVG_Rangefinder: WPS_Equipment_Rangefinder_Arc {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Rangefinder";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\NVGs\data\60th_rangefinder_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_facewear_rangefinder.rvmat"};
        NO_OVERLAY;
        NVG_THERMAL;
    };
    class solar_60th_NVG_HeavyVisor1: wps_attachments_nvg_commandvisor_1 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Heavy Visor 1";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\NVGs\data\60th_visor1_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_facewear_cc_visor1.rvmat"};
        NO_OVERLAY;
        NVG_THERMAL;
    };
    class solar_60th_NVG_HeavyVisor2: wps_attachments_nvg_commandvisor_2 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Heavy Visor 2";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\NVGs\data\60th_visor2_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_facewear_cc_visor2.rvmat"};
        NO_OVERLAY;
        NVG_THERMAL;
    };
};

// ACE Arsenal Extended: every NVG in one "NVG" entry, one category per role
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_NVGs {
            label = "NVG";
            author = "Caleb";
            options[] = { "ARF", "ARC", "Misc" };

            class ARF {
                label = "ARF";
                values[] = { "Chip" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Chip { label = "NVG Chip"; description = "Nothing on the helmet"; };
            };
            class ARC {
                label = "ARC";
                values[] = { "Rangefinder", "Heavy3_Atticus" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Rangefinder { label = "Rangefinder"; description = "Rangefinder"; };
                class Heavy3_Atticus { label = "Heavy Visor 3 (Atticus)"; description = "Atticus's Heavy Visor 3"; };
            };
            class Misc {
                label = "Misc";
                values[] = { "P2Visor", "Heavy1", "Heavy2" };
                changeingame = 0;
                alwaysSelectable = 1;
                class P2Visor { label = "P2 NVG Visor"; description = "P2 NVG Visor"; };
                class Heavy1 { label = "Heavy Visor 1"; description = "Heavy Visor 1"; };
                class Heavy2 { label = "Heavy Visor 2"; description = "Heavy Visor 2"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_NVG_Chip        { model = "solar_60th_NVGs"; ARF = "Chip"; };
        class solar_60th_NVG_Rangefinder { model = "solar_60th_NVGs"; ARC = "Rangefinder"; };
        class solar_60th_NVG_P2Visor     { model = "solar_60th_NVGs"; Misc = "P2Visor"; };
        class solar_60th_NVG_HeavyVisor1 { model = "solar_60th_NVGs"; Misc = "Heavy1"; };
        class solar_60th_NVG_HeavyVisor2 { model = "solar_60th_NVGs"; Misc = "Heavy2"; };
    };
};
