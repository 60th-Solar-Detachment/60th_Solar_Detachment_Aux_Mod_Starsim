#include "..\script_units.hpp"

class CfgPatches {
    class solar_60th_units_ARC {
        units[] = {"solar_60th_Soldier_ARC"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_units", "solar_60th_uniform_Uniforms_ARC", "solar_60th_uniform_Backpacks", "solar_60th_uniform_Headgear_ARC", "solar_60th_uniform_Vests", "solar_60th_uniform_NVGs"};
    };
};

// Westar-M5, 15 spare plasma cells, ARC Vest and helmet, Rangefinder
#define ARC_WEAPONS ROLE_WEAPONS("solar_60th_WestarM5")
#define ARC_MAGAZINES ROLE_MAGAZINES("3AS_60Rnd_EC50_Mag"), X15("3AS_60Rnd_EM50_RedPlasma")
#define ARC_LINKED ROLE_LINKED("solar_60th_Vest_ARC","solar_60th_Helmet_ARC_Base","solar_60th_NVG_Rangefinder")

class CfgVehicles {
    // 60th
    class solar_60th_Unit_ARC_Base;
    class solar_60th_Backpack_ARC;

    // Pre-filled backpack for this role (scope 1, only used by the soldier below)
    class solar_60th_Backpack_ARC_ARCLoadout: solar_60th_Backpack_ARC {
        scope = 1;
        ROLE_BACKPACK_CONTENTS;
    };

    class solar_60th_Soldier_ARC: solar_60th_Unit_ARC_Base {
        ROLE_IDENTITY;
        editorSubcategory = "solar_60th_edSubcat_ARC";
        displayName = "ARC Trooper";
        backpack = "solar_60th_Backpack_ARC_ARCLoadout";
        LOADOUT(ARC_WEAPONS,ARC_MAGAZINES,ROLE_ITEMS,ARC_LINKED);
    };
};
