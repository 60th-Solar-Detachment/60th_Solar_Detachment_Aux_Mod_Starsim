#include "..\..\Common\script_nvgs.hpp"

class CfgPatches {
    class solar_60th_uniform_ARC_NVG {
        units[] = {};
        weapons[] = {"solar_60th_NVG_Rangefinder"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_attachments"};
    };
};

// Textures shared with the look-only facewear are in data\attachments
class CfgWeapons {
    // Wolfpack Studios
    class WPS_Equipment_Rangefinder_Arc;

    class solar_60th_NVG_Rangefinder: WPS_Equipment_Rangefinder_Arc {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Rangefinder";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\attachments\60th_rangefinder_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_facewear_rangefinder.rvmat"};
        NO_OVERLAY;
        NVG_THERMAL;
    };
};

// ACE Arsenal Extended: the ARC category of "NVG" (Common\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_NVG_Rangefinder { model = "solar_60th_NVGs"; ARC = "Rangefinder"; };
    };
};
