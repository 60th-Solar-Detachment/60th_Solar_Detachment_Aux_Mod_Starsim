class CfgPatches {
    class solar_60th_equipment_HUD {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        requiredAddons[] = {"cba_main", "cba_settings", "ls_common", "solar_60th_equipment_cTab", "solar_60th_equipment_UI"}; // ls_common: Aurebesh font (ls_aurebesh)
    };
};

// 60th HUD, only while wearing a helmet with solar_60th_hud = 1 (every 60th helmet and its customs):
// a compass bar across the top, a heading-up squad radar with a squad list, a weapon panel, and a squad
// helmet cam feed in the bottom right. The Squad Cameras key opens a menu to pick whose helmet cam to watch, with a
// live preview; close it and their feed stays on the HUD. Helmet cams are cTab's: any helmet on cTab's helmet cam list
// (every 60th helmet and its customs) or a unit carrying a cTab helmet camera.
// Can hide vanilla weapon info and DUI while it's on. Everything is per player in
// Addon Options > 60th Solar Detachment > HUD, the keys are under Controls > Addon Options.
// Positions (and the compass and camera feed widths) are set in Options > Game > Layout, see CfgUIGrids below.
// A small Status panel above the radar shows your SR and LR radio channels (TFAR). Helmets with solar_60th_hud_notify[]
// also get a status light row per entry (Airborne helmets: {"airborne"}, the airborne condition the squad lead sets on
// the Squad Lead Panel).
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

// Layout editor (Options > Game > Layout): drag the parts of the HUD around, and stretch the compass and camera feed.
// The 60th has its own category ("60th Solar Detachment" in the dropdown): the editor only has 22 boxes per category
// and vanilla IGUI already uses 18, so the radar, status and others past the 22nd never showed up
// Saved in the player's profile as solar_60th_<name>_X/_Y/_W, read by solar_60th_fnc_hudLayout.
// Heights here only size the box in the editor, the panels fit their content. The camera feed's box matches its real
// height (the 2:1 feed grows with the width, so it is taller on wide screens) so its default spot stays on screen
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
