class CfgPatches {
    class solar_60th_equipment_Medical_Scanner {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        requiredAddons[] = {"cba_main", "cba_settings", "ace_medical_engine", "ace_medical_gui", "ls_common"}; // ls_common: Aurebesh font (ls_aurebesh)
    };
};

// Med Scanner: medics and doctors wearing a helmet with solar_60th_medScanner = 1 (no helmet has it until the medic
// helmet textures come in; add it to the medic helmet variants in uniform\Headgear)
// get a HUD panel with every squad member's medical status, distance and bearing, and injured squad members get a
// marker in the world. Two tiers, by ACE medic permissions (solar_60th_fnc_medScannerTier):
//   Basic (medic):     field HUD: status, blood, time down, bleeding, tourniquets, fractures. No scanner interface
//   Advanced (doctor): full HUD with vitals and KAT readings, and the Open Scanner key opens the full interface:
//                      pick a squad member and see everything wrong with them, live.
// Works with plain ACE, and reads KAT Advanced Medical too when it's loaded (airway, breathing, rhythm, temperature...).
// Colours, position, size and features are in Addon Options > 60th Solar Detachment > Med Scanner;
// the keys are under Controls > Addon Options.
class Extended_PreInit_EventHandlers {
    class solar_60th_medScanner {
        init = "call compileScript ['\z\solar_60th\addons\equipment\Medical\Scanner\XEH_preInit.sqf']";
    };
};

class CfgFunctions {
    class solar_60th {
        class medScanner {
            file = "\z\solar_60th\addons\equipment\Medical\Scanner\functions";
            class medScannerInit { postInit = 1; };
            class medScannerUpdate {};
            class medScannerCreate {};
            class medScannerSquad {};
            class medScannerTier {};
            class medScannerStatus {};
            class medScannerVitals {};
            class medScannerScan {};
            class medScannerTime {};
            class medScannerFillList {};
            class medScannerOpen {};
            class medScannerDialog {};
        };
    };
};

// Layout editor (Options > Game > Layout): drag the panel and stretch it sideways for its width.
// Read by solar_60th_fnc_hudLayout. The height only sizes the box in the editor, the panel fits its rows
class CfgUIGrids {
    class IGUI {
        class Presets {
            class Arma3 {
                class Variables {
                    solar_60th_medScanner_grid[] = {{"safeZoneX + 0.01 * safeZoneW", "safeZoneY + 0.12 * safeZoneH", "0.24 * safeZoneW", "0.3 * safeZoneH"}, "(((safeZoneW / safeZoneH) min 1.2) / 40)", "((((safeZoneW / safeZoneH) min 1.2) / 1.2) / 25)"};
                };
            };
        };
        class Variables {
            class solar_60th_medScanner_grid {
                displayName = "60th: Med Scanner";
                description = "Squad medical panel (medic helmets). Drag to move, stretch sideways to change its width.";
                preview = "#(argb,8,8,3)color(0.85,0.52,0.17,0.35)";
                saveToProfile[] = {0, 1, 2};
                canResize = 1;
            };
        };
    };
};

class RscText;
class RscStructuredText;

#include "dialog.hpp"

// Building blocks the HUD creates at runtime (solar_60th_fnc_medScannerCreate)
class solar_60th_medScanner_box: RscText {
    x = 0; y = 0; w = 0; h = 0;
    text = "";
    colorBackground[] = {0, 0, 0, 0};
};
class solar_60th_medScanner_text: RscStructuredText {
    x = 0; y = 0; w = 0; h = 0;
    size = 0.026;
    colorBackground[] = {0, 0, 0, 0};
    class Attributes {
        font = "RobotoCondensed";
        color = "#ffffff";
        align = "left";
        shadow = 1;
    };
};

class RscTitles {
    class solar_60th_RscMedScanner {
        idd = -1;
        duration = 1e+011;
        fadeIn = 0;
        fadeOut = 0;
        movingEnable = 0;
        onLoad = "uiNamespace setVariable ['solar_60th_medScanner_display', _this select 0]";
        onUnload = "uiNamespace setVariable ['solar_60th_medScanner_display', displayNull]";

        // Positions, sizes and colours are set by solar_60th_fnc_medScannerUpdate from the addon options.
        // Header, rows and footer are created on top of these by solar_60th_fnc_medScannerCreate
        class controls {
            class Background: RscText {
                idc = 1;
                x = 0; y = 0; w = 0; h = 0;
                colorBackground[] = {0, 0, 0, 0.6};
            };
            // Accent rule along the top of the panel
            class Accent: RscText {
                idc = 2;
                x = 0; y = 0; w = 0; h = 0;
                colorBackground[] = {0.85, 0.52, 0.17, 1};
            };
        };
    };
};
