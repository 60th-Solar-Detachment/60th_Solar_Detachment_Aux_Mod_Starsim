class CfgPatches {
    class solar_60th_equipment_WristRockets {
        units[] = {};
        weapons[] = {"solar_60th_WristRocket_Ammo"};
        requiredVersion = 2.02;
        requiredAddons[] = {"ace_common", "ace_interaction", "solar_60th_uniform_Vests"};
    };
};

// Wrist rocket: only works while wearing the ARC Plates vest (or a vest that inherits from it).
// Comes loaded the first time the vest goes on, reload with ACE self-interaction > Equipment,
// fire with the CBA keybind (default Ctrl+R). Fires the 3AS B2 wrist rocket (3AS_R_DWRockets_AT).
class CfgFunctions {
    class solar_60th {
        class wristRockets {
            file = "\z\solar_60th\addons\equipment\WristRockets\functions";
            class wristRocketInit { postInit = 1; };
            class hasWristRocket {};
            class wristRocketAutoLoad {};
            class wristRocketLoad {};
            class wristRocketUnload {};
            class wristRocketFire {};
        };
    };
};

class CfgWeapons {
    // ACE / CBA
    class ACE_ItemCore;
    class CBA_MiscItem_ItemInfo;

    class solar_60th_WristRocket_Ammo: ACE_ItemCore {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Wrist Rocket Ammo";
        descriptionShort = "A single rocket for the ARC wrist launcher. Load it through ACE self-interaction.";
        class ItemInfo: CBA_MiscItem_ItemInfo {
            mass = 10;
        };
    };
};

class CfgVehicles {
    class Man;
    class CAManBase: Man {
        class ACE_SelfActions {
            class ACE_Equipment {
                class solar_60th_WristRocket_Load {
                    displayName = "Load Wrist Rocket";
                    condition = "[_player] call solar_60th_fnc_hasWristRocket && {!(_player getVariable ['solar_60th_wristRocket_loaded', false])} && {'solar_60th_WristRocket_Ammo' in (items _player)}";
                    statement = "[_player] call solar_60th_fnc_wristRocketLoad";
                    exceptions[] = {"isNotInside", "isNotSitting"};
                };
                class solar_60th_WristRocket_Unload {
                    displayName = "Unload Wrist Rocket";
                    condition = "[_player] call solar_60th_fnc_hasWristRocket && {_player getVariable ['solar_60th_wristRocket_loaded', false]}";
                    statement = "[_player] call solar_60th_fnc_wristRocketUnload";
                    exceptions[] = {"isNotInside", "isNotSitting"};
                };
            };
        };
    };
};
