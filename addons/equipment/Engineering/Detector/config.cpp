class CfgPatches {
    class solar_60th_equipment_Engineering_Detector {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        requiredAddons[] = {"cba_main", "cba_settings", "ls_common", "solar_60th_equipment_UI"}; // ls_common: Aurebesh font (ls_aurebesh)
    };
};

// Mine detector HUD, engineer helmets only (solar_60th_mineDetector = 1).
// Toggle key turns on a sweep scope for mines/explosives in a cone in front of you. Contacts stay on it for a bit after

class Extended_PreInit_EventHandlers {
    class solar_60th_mineDetector {
        init = "call compileScript ['\z\solar_60th\addons\equipment\Engineering\Detector\XEH_preInit.sqf']";
    };
};

class CfgFunctions {
    class solar_60th {
        class mineDetector {
            file = "\z\solar_60th\addons\equipment\Engineering\Detector\functions";
            class mineDetectorInit { postInit = 1; };
            class mineDetectorToggle {};
            class mineDetectorCanUse {};
            class mineDetectorScan {};
            class mineDetectorCreate {};
            class mineDetectorUpdate {};
        };
    };
};

// layout editor box, only the width matters, height fits the content
class CfgUIGrids {
    class solar_60th {
        displayName = "60th Solar Detachment";
        class Presets {
            class Arma3 {
                displayName = "Default";
                default = 1;
                class Variables {
                    solar_60th_mineDetector_grid[] = {{"safeZoneX + 0.78 * safeZoneW", "safeZoneY + 0.2 * safeZoneH", "0.19 * safeZoneW", "0.3 * safeZoneH"}, "(((safeZoneW / safeZoneH) min 1.2) / 40)", "((((safeZoneW / safeZoneH) min 1.2) / 1.2) / 25)"};
                };
            };
        };
        class Variables {
            class solar_60th_mineDetector_grid {
                displayName = "60th: Mine Detector";
                description = "Mine detector scope and readout. Drag to move, stretch sideways to change its width.";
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

// base controls for mineDetectorCreate
class solar_60th_mineDetector_box: RscText {
    x = 0; y = 0; w = 0; h = 0;
    text = "";
    colorBackground[] = {0, 0, 0, 0};
};
class solar_60th_mineDetector_line: RscPicture {
    x = 0; y = 0; w = 0; h = 0;
    text = "#(argb,8,8,3)color(1,1,1,1)";
    colorText[] = {1, 1, 1, 1};
};
class solar_60th_mineDetector_text: RscStructuredText {
    x = 0; y = 0; w = 0; h = 0;
    size = 0.026;
    colorBackground[] = {0, 0, 0, 0};
    class Attributes {
        font = "RobotoCondensed";
        color = "#dddddd";
        align = "left";
        shadow = 1;
    };
};

class RscTitles {
    class solar_60th_RscMineDetector {
        idd = -1;
        duration = 1e+011;
        fadeIn = 0;
        fadeOut = 0;
        movingEnable = 0;
        onLoad = "uiNamespace setVariable ['solar_60th_mineDetector_display', _this select 0]";
        onUnload = "uiNamespace setVariable ['solar_60th_mineDetector_display', displayNull]";

        // positions/colours get set in mineDetectorUpdate, the rest is created in mineDetectorCreate
        class controls {
            class Background: RscText {
                idc = 1;
                x = 0; y = 0; w = 0; h = 0;
                colorBackground[] = {0.08, 0.08, 0.08, 0.7};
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
