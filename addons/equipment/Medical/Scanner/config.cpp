class CfgPatches {
    class solar_60th_equipment_Medical_Scanner {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        requiredAddons[] = {"cba_main", "cba_settings", "ace_medical_engine"};
    };
};

// Med Scanner HUD: while wearing an NVG with solar_60th_medScanner = 1 (the [60th] Med Scanner), a panel in the
// top left shows every squad member's medical status. Colours, position and size are in
// Addon Options > 60th Solar Detachment > Med Scanner; the show/hide key is under Controls > Addon Options.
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
            class medScannerStatus {};
        };
    };
};

class RscText;
class RscStructuredText;

class RscTitles {
    class solar_60th_RscMedScanner {
        idd = -1;
        duration = 1e+011;
        fadeIn = 0;
        fadeOut = 0;
        movingEnable = 0;
        onLoad = "uiNamespace setVariable ['solar_60th_medScanner_display', _this select 0]";
        onUnload = "uiNamespace setVariable ['solar_60th_medScanner_display', displayNull]";

        // Positions, sizes and colours are set by solar_60th_fnc_medScannerUpdate from the addon options
        class controls {
            class Background: RscText {
                idc = 1;
                x = 0; y = 0; w = 0; h = 0;
                colorBackground[] = {0, 0, 0, 0.6};
            };
            class Accent: RscText {
                idc = 2;
                x = 0; y = 0; w = 0; h = 0;
                colorBackground[] = {0.35, 0.75, 0.95, 1};
            };
            class Content: RscStructuredText {
                idc = 3;
                x = 0; y = 0; w = 0; h = 0;
                size = 0.032;
                colorBackground[] = {0, 0, 0, 0};
                class Attributes {
                    font = "RobotoCondensed";
                    color = "#ffffff";
                    align = "left";
                    shadow = 1;
                };
            };
        };
    };
};
