#include "..\script_units.hpp"

class CfgPatches {
    class solar_60th_units_Airborne {
        units[] = {"solar_60th_Soldier_Airborne"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_units", "solar_60th_uniform_Uniforms_Reservist", "solar_60th_uniform_Backpacks", "solar_60th_uniform_Headgear_Airborne", "solar_60th_uniform_Vests", "solar_60th_uniform_NVGs"};
    };
};

// DC-15C, 15 spare DC-15C cells and 5 spare DC-17S cells, Airborne vest and helmet, NVG Chip
#define AIRBORNE_WEAPONS ROLE_WEAPONS("solar_60th_DC15C")
#define AIRBORNE_MAGAZINES ROLE_MAGAZINES("3AS_40Rnd_EC40_Mag"), X15("3AS_40Rnd_EC40_Mag"), X5("3AS_16Rnd_EC20_Mag")
#define AIRBORNE_LINKED ROLE_LINKED("solar_60th_Vest_Airborne1","solar_60th_Helmet_Airborne_Base","solar_60th_NVG_Chip")

class CfgVehicles {
    // 60th
    class solar_60th_Unit_P2_Base;
    class solar_60th_Jetpack_JT12;

    // Pre-filled backpack for this role (scope 1, only used by the soldier below)
    class solar_60th_Jetpack_JT12_AirborneLoadout: solar_60th_Jetpack_JT12 {
        scope = 1;
        ROLE_BACKPACK_CONTENTS;
    };

    class solar_60th_Soldier_Airborne: solar_60th_Unit_P2_Base {
        ROLE_IDENTITY;
        editorSubcategory = "solar_60th_edSubcat_Airborne";
        displayName = "Airborne Trooper";
        backpack = "solar_60th_Jetpack_JT12_AirborneLoadout";
        LOADOUT(AIRBORNE_WEAPONS,AIRBORNE_MAGAZINES,ROLE_ITEMS,AIRBORNE_LINKED);
    };
};
