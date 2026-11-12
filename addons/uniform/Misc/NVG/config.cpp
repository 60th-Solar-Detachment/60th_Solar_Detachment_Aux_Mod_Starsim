#include "..\..\Common\script_nvgs.hpp"

class CfgPatches {
    class solar_60th_uniform_Misc_NVG {
        units[] = {};
        weapons[] = {"solar_60th_NVG_P2Visor", "solar_60th_NVG_HeavyVisor1", "solar_60th_NVG_HeavyVisor2"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_attachments"};
    };
};

// Textures shared with the look-only facewear are in data\attachments
class CfgWeapons {
    // Wolfpack Studios
    class WPS_NVGGoggles;
    class wps_attachments_nvg_commandvisor_1;
    class wps_attachments_nvg_commandvisor_2;

    class solar_60th_NVG_P2Visor: WPS_NVGGoggles {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] P2 NVG Visor";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\attachments\60th_nvg_base_co.paa", "\z\wps\addons\attachments\data\nvg\NVGGogglesLight_co.paa"}; // Visor, Light
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_nvg_p1.rvmat", "\z\wps\addons\attachments\data\nvg\NVGGogglesLight.rvmat"};
        NO_OVERLAY;
        NVG_THERMAL;
    };
    class solar_60th_NVG_HeavyVisor1: wps_attachments_nvg_commandvisor_1 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Heavy Visor 1";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\attachments\60th_visor1_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_facewear_cc_visor1.rvmat"};
        NO_OVERLAY;
        NVG_THERMAL;
    };
    class solar_60th_NVG_HeavyVisor2: wps_attachments_nvg_commandvisor_2 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Heavy Visor 2";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\attachments\60th_visor2_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_facewear_cc_visor2.rvmat"};
        NO_OVERLAY;
        NVG_THERMAL;
    };
};

// ACE Arsenal Extended: the Misc category of "NVG" (Common\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_NVG_P2Visor     { model = "solar_60th_NVGs"; Misc = "P2Visor"; };
        class solar_60th_NVG_HeavyVisor1 { model = "solar_60th_NVGs"; Misc = "Heavy1"; };
        class solar_60th_NVG_HeavyVisor2 { model = "solar_60th_NVGs"; Misc = "Heavy2"; };
    };
};
