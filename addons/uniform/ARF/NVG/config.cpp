#include "..\..\Common\script_nvgs.hpp"

class CfgPatches {
    class solar_60th_uniform_ARF_NVG {
        units[] = {};
        weapons[] = {"solar_60th_NVG_Chip"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_attachments"};
    };
};

// textures in data\attachments
class CfgWeapons {
    // Wolfpack Studios
    class WPS_NVGChip;

    // No model on the helmet
    class solar_60th_NVG_Chip: WPS_NVGChip {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] NVG Chip";
        NO_OVERLAY;
        NVG_THERMAL;
    };
};

// ACEAX: ARF NVGs
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_NVG_Chip        { model = "solar_60th_NVGs"; ARF = "Chip"; };
    };
};
