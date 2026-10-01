class CfgPatches {
    class solar_60th_equipment_Engineering_Detector {
        units[] = {};
        weapons[] = {"solar_60th_MineDetector"};
        requiredVersion = 2.14;
        requiredAddons[] = {"cba_main", "cba_settings", "A3_Weapons_F", "ls_common"}; // ls_common: Aurebesh font (ls_aurebesh)
    };
};

// Mine Detector HUD: carrying a [60th] Mine Detector, the Toggle Mine Detector key turns on a sweep scope that picks up
// mines and explosives in a cone in front of you. Contacts show on the scope and in a signal meter,
// and stay remembered for a while after you sweep past them. Range, cone and memory are server settings;
// position, size and colours are per player. All in Addon Options > 60th Solar Detachment > Mine Detector,
// the key is under Controls > Addon Options.
//
// Any item with solar_60th_mineDetector = 1 works, so customs inheriting from the [60th] Mine Detector do too

class CfgWeapons {
    class CBA_MiscItem;
    class CBA_MiscItem_ItemInfo;

    class solar_60th_MineDetector: CBA_MiscItem {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Mine Detector";
        descriptionShort = "Sweeps for mines and explosives. Turn it on with the Toggle Mine Detector key.";
        picture = "\A3\Weapons_F\Items\data\UI\gear_MineDetector_CA.paa";
        model = "\a3\Weapons_F\Ammo\mag_minedetector.p3d";
        solar_60th_mineDetector = 1;
        class ItemInfo: CBA_MiscItem_ItemInfo {
            mass = 20; // 2 lb, same as the vanilla mine detector
        };
    };
};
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

// Layout editor (Options > Game > Layout): drag the panel and stretch it sideways for its width.
// Read by solar_60th_fnc_hudLayout. The height only sizes the box in the editor, the panel fits its content
class CfgUIGrids {
    class IGUI {
        class Presets {
            class Arma3 {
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

// Building blocks the HUD creates at runtime (solar_60th_fnc_mineDetectorCreate)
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

        // Positions, sizes and colours are set by solar_60th_fnc_mineDetectorUpdate from the addon options.
        // The scope, meter and readout are created on top of these by solar_60th_fnc_mineDetectorCreate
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
