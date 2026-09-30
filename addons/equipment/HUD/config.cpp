class CfgPatches {
    class solar_60th_equipment_HUD {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        requiredAddons[] = {"cba_main", "cba_settings", "solar_60th_equipment_cTab"};
    };
};

// 60th HUD, only while wearing a helmet with solar_60th_hud = 1 (for now just the [60th] Clone Airborne Helmet (Dev)):
// a compass bar across the top, a heading-up squad radar with a squad list, a weapon panel, and a squad
// helmet cam feed in the bottom right. The Squad Cameras key opens a menu to pick whose helmet cam to watch, with a
// live preview; close it and their feed stays on the HUD. Helmet cams are cTab's: any helmet on cTab's helmet cam list
// (every 60th helmet and its customs) or a unit carrying a cTab helmet camera.
// Can hide vanilla weapon info and DUI while it's on. Everything is per player in
// Addon Options > 60th Solar Detachment > HUD, the keys are under Controls > Addon Options.
class Extended_PreInit_EventHandlers {
    class solar_60th_hud {
        init = "call compileScript ['\z\solar_60th\addons\equipment\HUD\XEH_preInit.sqf']";
    };
};

class CfgFunctions {
    class solar_60th {
        class hud {
            file = "\z\solar_60th\addons\equipment\HUD\functions";
            class hudInit { postInit = 1; };
            class hudCreate {};
            class hudUpdate {};
            class hudFrame {};
            class hudHasCam {};
            class hudCanUse {};
            class hudCamera {};
            class hudCamOpen {};
            class hudCamDialog {};
            class hudHideOthers {};
        };
    };
};

class RscText;
class RscStructuredText;
class RscPicture;

// Building blocks the HUD creates at runtime (solar_60th_fnc_hudCreate)
class solar_60th_hud_box: RscText {
    x = 0; y = 0; w = 0; h = 0;
    text = "";
    colorBackground[] = {0, 0, 0, 0};
};
class solar_60th_hud_picture: RscPicture {
    x = 0; y = 0; w = 0; h = 0;
    text = "";
    colorText[] = {1, 1, 1, 1};
};
class solar_60th_hud_text: RscStructuredText {
    x = 0; y = 0; w = 0; h = 0;
    size = 0.033;
    colorBackground[] = {0, 0, 0, 0};
    class Attributes {
        font = "RobotoCondensed";
        color = "#dddddd";
        align = "left";
        shadow = 1;
    };
};

#include "dialog.hpp"

class RscTitles {
    class solar_60th_RscHud {
        idd = -1;
        duration = 1e+011;
        fadeIn = 0;
        fadeOut = 0;
        movingEnable = 0;
        onLoad = "uiNamespace setVariable ['solar_60th_hud_display', _this select 0]";
        onUnload = "uiNamespace setVariable ['solar_60th_hud_display', displayNull]";
        // Every control is created by solar_60th_fnc_hudCreate
        class controls {};
    };
};
