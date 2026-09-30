class CfgPatches {
    class solar_60th_equipment_Medical_Scanner {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        requiredAddons[] = {"cba_main", "cba_settings", "ace_medical_engine", "ace_medical_gui"};
    };
};

// Med Scanner: while wearing an NVG with solar_60th_medScanner = 1 (the [60th] Med Scanner), a HUD panel shows every
// squad member's medical status, vitals, distance and bearing, and injured squad members get a marker in the world.
// The Open Scanner key opens the full interface: pick a squad member and see everything wrong with them, live.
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
            class Accent: RscText {
                idc = 2;
                x = 0; y = 0; w = 0; h = 0;
                colorBackground[] = {0.35, 0.75, 0.95, 1};
            };
        };
    };
};
