class CfgPatches {
    class solar_60th_equipment_Medical_Scanner {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        requiredAddons[] = {"cba_main", "cba_settings", "ace_medical_engine", "ls_common", "solar_60th_equipment_UI"}; // ls_common: Aurebesh font (ls_aurebesh)
    };
};

// Med Scanner. Medic helmets (solar_60th_medScanner = 1) get a panel with the squad's medical status, distance and
// bearing, plus world markers on casualties. Add the flag to any new medic helmet.
//   Basic (medic):     status, blood, time down, bleeding, TQs, fractures
//   Advanced (doctor): everything + vitals and KAT stuff
// Works with plain ACE, reads KAT too if it's loaded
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
            class medScannerTime {};
            class medScannerFillList {}; // used by the HUD's Squad Cameras menu
        };
    };
};

// layout editor box, only the width matters
class CfgUIGrids {
    class solar_60th {
        displayName = "60th Solar Detachment";
        class Presets {
            class Arma3 {
                displayName = "Default";
                default = 1;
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

// base controls for medScannerCreate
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

        // positions/colours set in medScannerUpdate, rest created in medScannerCreate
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
