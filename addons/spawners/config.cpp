class CfgPatches {
    class solar_60th_spawners {
        name = "60th Solar Detachment - Vehicle Spawners";
        author = "Caleb";
        units[] = {
            "solar_60th_spawner_terminal_Air",
            "solar_60th_spawner_terminal_Ground",
            "solar_60th_spawner_pad_Air",
            "solar_60th_spawner_pad_Ground"
        };
        weapons[] = {};
        requiredVersion = 2.14;
        requiredAddons[] = {
            "solar_60th_main",
            "solar_60th_vehicles",
            "solar_60th_equipment_HUD", // menu styling and colours
            "rri_armoury_props_Console", // terminal model
            "cba_main",
            "cba_settings",
            "ace_interact_menu",
            "ace_dragging"
        };
    };
};

// Vehicle spawners, Air and Ground terminals. Lists every solar_60th_faction vehicle of that kind.
// Spawns on synced pads, then pads in the search radius (zeus), then in front of the terminal.
// Wrecks on a pad get cleared, anything alive blocks it
class Extended_PreInit_EventHandlers {
    class solar_60th_spawners {
        init = "call compileScript ['\z\solar_60th\addons\spawners\XEH_preInit.sqf']";
    };
};

class CfgFunctions {
    class solar_60th {
        class spawners {
            file = "\z\solar_60th\addons\spawners\functions";
            class spawnerInit { postInit = 1; };
            class spawnerVehicles {};
            class spawnerOpen {};
            class spawnerSelect {};
            class spawnerStatus {};
            class spawnerSpawn {};
            class spawnerDespawn {};
            class spawnerServerSpawn {};
            class spawnerServerDespawn {};
            class spawnerFindSpot {};
            class spawnerVehicleRadius {};
            class spawnerEdenInit {};
            class spawnerEdenDraw {};
        };
    };
};

// Eden: draw the spawn pads' radius rings
class Cfg3DEN {
    class EventHandlers {
        class solar_60th_spawners {
            onMissionNew = "call solar_60th_fnc_spawnerEdenInit";
            onMissionLoad = "call solar_60th_fnc_spawnerEdenInit";
            onMissionPreviewEnd = "call solar_60th_fnc_spawnerEdenInit";
            onTerrainNew = "call solar_60th_fnc_spawnerEdenInit";
        };
    };
};

class CfgEditorCategories {
    class solar_60th_spawner_editorCategory {
        displayName = "[60th] Solar Detachment - Spawners";
    };
};
class CfgEditorSubcategories {
    class solar_60th_spawner_edSubcat_Terminals {
        displayName = "Terminals";
    };
    class solar_60th_spawner_edSubcat_Pads {
        displayName = "Spawn Pads";
    };
};

class CfgVehicles {
    class rri_armoury_props_Console_console1;
    class Land_HelipadEmpty_F;

    class solar_60th_spawner_terminal_base: rri_armoury_props_Console_console1 {
        scope = 1;
        scopeCurator = 0;
        author = "Caleb";
        editorCategory = "solar_60th_spawner_editorCategory";
        editorSubcategory = "solar_60th_spawner_edSubcat_Terminals";
        solar_60th_spawner_type = "";
        allowDamage = 0;
        destrType = "DestructNo";
        ace_dragging_canDrag = 0;
        ace_dragging_canCarry = 0;

        class ACE_Actions {
            class ACE_MainActions {
                displayName = "Interactions";
                selection = "";
                position = "[0, 0, 1]";
                distance = 4;
                condition = "true";
                class solar_60th_spawner_open {
                    displayName = "Open Vehicle Spawner";
                    condition = "true";
                    statement = "[_target] call solar_60th_fnc_spawnerOpen";
                    icon = "\z\solar_60th\addons\data\60th_sd_logo_512_ca.paa";
                    exceptions[] = {};
                };
            };
        };
    };

    class solar_60th_spawner_terminal_Air: solar_60th_spawner_terminal_base {
        scope = 2;
        scopeCurator = 2;
        displayName = "[60th] Air Vehicle Spawner";
        solar_60th_spawner_type = "Air";
    };
    class solar_60th_spawner_terminal_Ground: solar_60th_spawner_terminal_base {
        scope = 2;
        scopeCurator = 2;
        displayName = "[60th] Ground Vehicle Spawner";
        solar_60th_spawner_type = "Ground";
    };

    // invisible pad, sync to a terminal in Eden. vehicle spawns facing the pad's direction.
    // only vehicles that fit the radius spawn on it. Eden draws the ring (spawnerEdenDraw), red if overlapping
    class solar_60th_spawner_pad_base: Land_HelipadEmpty_F {
        scope = 1;
        scopeCurator = 0;
        author = "Caleb";
        editorCategory = "solar_60th_spawner_editorCategory";
        editorSubcategory = "solar_60th_spawner_edSubcat_Pads";
        solar_60th_spawner_type = "";
        solar_60th_spawner_radius = 12; // Zeus placed pads, and the Eden default

        class Attributes {
            class solar_60th_spawner_radius {
                displayName = "Pad Radius (m)";
                tooltip = "How big the pad is. Only vehicles that fit inside it spawn here, and Eden draws it as a ring. The label shows how many of the terminal's vehicles fit.";
                property = "solar_60th_spawner_radius";
                control = "EditShort";
                typeName = "NUMBER";
                defaultValue = "12";
                expression = "_this setVariable ['solar_60th_spawner_radius', _value, true];";
            };
        };
    };
    class solar_60th_spawner_pad_Air: solar_60th_spawner_pad_base {
        scope = 2;
        scopeCurator = 2;
        displayName = "[60th] Air Spawn Pad";
        solar_60th_spawner_type = "Air";
        solar_60th_spawner_radius = 15;
        class Attributes: Attributes {
            class solar_60th_spawner_radius: solar_60th_spawner_radius {
                defaultValue = "15";
            };
        };
    };
    class solar_60th_spawner_pad_Ground: solar_60th_spawner_pad_base {
        scope = 2;
        scopeCurator = 2;
        displayName = "[60th] Ground Spawn Pad";
        solar_60th_spawner_type = "Ground";
    };
};

class RscPicture;
class RscListBox;
class solar_60th_hud_dlgBox;
class solar_60th_hud_dlgTab;
class solar_60th_hud_dlgRule;
class solar_60th_hud_dlgText;
class solar_60th_hud_dlgButton;

#include "dialog.hpp"
