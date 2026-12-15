class CfgPatches {
    class solar_60th_equipment_HUD {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        requiredAddons[] = {"cba_main", "cba_settings", "ls_common", "solar_60th_equipment_cTab", "solar_60th_equipment_UI"}; // ls_common: Aurebesh font (ls_aurebesh)
    };
};

// 60th HUD, shows while wearing a helmet with solar_60th_hud = 1 (all our helmets + customs).
// Compass, squad radar + list, status panel (TFAR radios, wrist launcher, solar_60th_hud_notify[] rows),
// weapon panel and a helmet cam feed (cTab's helmet cams). Can hide vanilla weapon info and DUI.
// Settings are client side, positions are in the layout editor (CfgUIGrids below)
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
            class hudRadar {};
            class hudNotify {};
            class hudWeapon {};
            class hudCamFeed {};
            class hudFrame {};
            class hudHasCam {};
            class hudCanUse {};
            class hudIsMedic {};
            class hudCamera {};
            class hudCamOpen {};
            class hudCamDialog {};
            class hudHideOthers {};
            class hudBrackets {};
            class hudLayout {};
            class hudStatusColor {};
        };
    };
};

// Layout editor stuff. We need our own category, the editor only shows 22 boxes per category and vanilla already
// uses 18 so ours past that never showed up. Saved to profile as solar_60th_<name>_X/_Y/_W (see hudLayout).
// Heights only matter for the editor box, except the cam feed which matches its real height so it stays on screen
class CfgUIGrids {
    class solar_60th {
        displayName = "60th Solar Detachment";
        class Presets {
            class Arma3 {
                displayName = "Default";
                default = 1;
                class Variables {
                    solar_60th_hud_compass_grid[] = {{"safeZoneX + 0.3 * safeZoneW", "safeZoneY + 0.01 * safeZoneH", "0.4 * safeZoneW", "0.044 * safeZoneH"}, "(((safeZoneW / safeZoneH) min 1.2) / 40)", "((((safeZoneW / safeZoneH) min 1.2) / 1.2) / 25)"};
                    solar_60th_hud_radar_grid[] = {{"safeZoneX + 0.01 * safeZoneW", "safeZoneY + 0.74 * safeZoneH", "0.13 * safeZoneH * (pixelW / pixelH) + 0.1 * safeZoneW + 0.025", "0.17 * safeZoneH"}, "(((safeZoneW / safeZoneH) min 1.2) / 40)", "((((safeZoneW / safeZoneH) min 1.2) / 1.2) / 25)"};
                    solar_60th_hud_notify_grid[] = {{"safeZoneX + 0.01 * safeZoneW", "safeZoneY + 0.655 * safeZoneH", "0.11 * safeZoneW", "0.075 * safeZoneH"}, "(((safeZoneW / safeZoneH) min 1.2) / 40)", "((((safeZoneW / safeZoneH) min 1.2) / 1.2) / 25)"};
                    solar_60th_hud_weapon_grid[] = {{"safeZoneX + 0.785 * safeZoneW", "safeZoneY + 0.01 * safeZoneH", "0.21 * safeZoneW", "0.1 * safeZoneH"}, "(((safeZoneW / safeZoneH) min 1.2) / 40)", "((((safeZoneW / safeZoneH) min 1.2) / 1.2) / 25)"};
                    solar_60th_hud_cam_grid[] = {{"safeZoneX + 0.805 * safeZoneW", "safeZoneY + 0.97 * safeZoneH - (0.095 * safeZoneW + 0.08)", "0.19 * safeZoneW", "0.095 * safeZoneW + 0.08"}, "(((safeZoneW / safeZoneH) min 1.2) / 40)", "((((safeZoneW / safeZoneH) min 1.2) / 1.2) / 25)"};
                };
            };
        };
        class Variables {
            class solar_60th_hud_compass_grid {
                displayName = "60th HUD: Compass";
                description = "Heading tape. Drag to move, stretch sideways to change its width.";
                preview = "#(argb,8,8,3)color(0.85,0.52,0.17,0.35)";
                saveToProfile[] = {0, 1, 2};
                canResize = 1;
            };
            class solar_60th_hud_radar_grid {
                displayName = "60th HUD: Squad Radar";
                description = "Squad radar and squad list. Size comes from the HUD Scale option.";
                preview = "#(argb,8,8,3)color(0.85,0.52,0.17,0.35)";
                saveToProfile[] = {0, 1};
                canResize = 0;
            };
            class solar_60th_hud_notify_grid {
                displayName = "60th HUD: Status";
                description = "Radio channels and status lights (Airborne helmets). Sits on top of the squad radar until you move it. Size comes from the HUD Scale option.";
                preview = "#(argb,8,8,3)color(0.85,0.52,0.17,0.35)";
                saveToProfile[] = {0, 1};
                canResize = 0;
            };
            class solar_60th_hud_weapon_grid {
                displayName = "60th HUD: Weapon Panel";
                description = "Weapon, fire mode, ammo and grenades. Size comes from HUD Scale, plus Weapon Panel Width and Height in Addon Options.";
                preview = "#(argb,8,8,3)color(0.85,0.52,0.17,0.35)";
                saveToProfile[] = {0, 1};
                canResize = 0;
            };
            class solar_60th_hud_cam_grid {
                displayName = "60th HUD: Helmet Cam Feed";
                description = "Squad helmet cam feed. Drag to move, stretch sideways to change its width.";
                preview = "#(argb,8,8,3)color(0.85,0.52,0.17,0.35)";
                saveToProfile[] = {0, 1, 2};
                canResize = 1;
            };
        };
    };
};

class RscText;
class RscStructuredText;
class RscPicture;

// base controls for hudCreate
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
