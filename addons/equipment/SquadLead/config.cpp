class CfgPatches {
    class solar_60th_equipment_SquadLead {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        // HUD for dialog bits/colours, Scanner for squad list/status
        requiredAddons[] = {"cba_main", "ls_common", "solar_60th_equipment_HUD", "solar_60th_equipment_Medical_Scanner"};
    };
};

// Squad Lead Panel, helmets with solar_60th_slPanel = 1 (Dawn, Atlas).
//   Squad Status:    ammo/launcher/medical light per member
//   Airborne Status: sets the jetpack condition (G/Y/R/B) for everyone, shows on Airborne HUDs
class CfgFunctions {
    class solar_60th {
        class slPanel {
            file = "\z\solar_60th\addons\equipment\SquadLead\functions";
            class slPanelInit { postInit = 1; };
            class slPanelCanUse {};
            class slPanelOpen {};
            class slPanelUpdate {};
            class slPanelMember {};
            class slPanelSetAirborne {};
        };
    };
};

#include "dialog.hpp"
