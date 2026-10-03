class CfgPatches {
    class solar_60th_equipment_SquadLead {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        // HUD: dialog building blocks and status colours. Med Scanner: squad list and medical status
        requiredAddons[] = {"cba_main", "ls_common", "solar_60th_equipment_HUD", "solar_60th_equipment_Medical_Scanner"};
    };
};

// Squad Lead Panel: squad leads wearing a helmet with solar_60th_slPanel = 1 (for now only Dawn's Airborne helmet,
// uniform\Headgear\Airborne)
// open it with the Squad Lead Panel key (Controls > Addon Options > 60th Solar Detachment). Sections on the left:
//   Squad Status:    every squad member (SL / MED tagged) with a status light for their rifle mags, launcher and
//                    medical state (from the Med Scanner)
//   Airborne Status: set the airborne condition, Green / Yellow / Red / Black, for how freely jetpacks may be used.
//                    Shared with everyone, and shown on the Notifications panel of every Airborne helmet's HUD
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
