#include "..\script_units.hpp"

class CfgPatches {
    class solar_60th_units_ARF {
        units[] = {"solar_60th_Soldier_ARF"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_units", "solar_60th_uniform_Uniforms_Reservist", "solar_60th_uniform_Backpacks", "solar_60th_uniform_Headgear_ARF", "solar_60th_uniform_Vests", "solar_60th_uniform_NVGs", "solar_60th_uniform_Facewear_ARF"};
    };
};

// Firepuncher, 5 spare DC-17S cells and 10 spare Firepuncher magazines, ARF Vest and helmet, NVG Chip
#define ARF_WEAPONS ROLE_WEAPONS("solar_60th_Firepuncher")
#define ARF_MAGAZINES ROLE_MAGAZINES("ls_magazine_firepuncher"), X5("3AS_16Rnd_EC20_Mag"), X10("ls_magazine_firepuncher")
#define ARF_LINKED ROLE_LINKED("solar_60th_Vest_ARF","solar_60th_Helmet_ARF_Base","solar_60th_NVG_Chip")

class CfgVehicles {
    // 60th
    class solar_60th_Unit_P2_Base;
    class solar_60th_Backpack_MiniLR;

    // Pre-filled backpack for this role (scope 1, only used by the soldier below)
    class solar_60th_Backpack_MiniLR_ARFLoadout: solar_60th_Backpack_MiniLR {
        scope = 1;
        ROLE_BACKPACK_CONTENTS;
    };

    // NoGlasses (ROLE_IDENTITY) leaves the facewear slot for ours (InitPost below)
    class solar_60th_Soldier_ARF: solar_60th_Unit_P2_Base {
        ROLE_IDENTITY;
        editorSubcategory = "solar_60th_edSubcat_ARF";
        displayName = "ARF Trooper";
        backpack = "solar_60th_Backpack_MiniLR_ARFLoadout";
        LOADOUT(ARF_WEAPONS,ARF_MAGAZINES,ROLE_ITEMS,ARF_LINKED);
    };
};

// Facewear can't be set in a unit config, so it is added when the unit spawns (unless it already has some)
class Extended_InitPost_EventHandlers {
    class solar_60th_Soldier_ARF {
        class solar_60th_facewear {
            init = "params ['_unit']; if (local _unit && {goggles _unit == ''}) then {_unit addGoggles 'solar_60th_Facewear_ARF_Flap'};";
        };
    };
};
