class CfgPatches {
    class solar_60th_uniform_Customs {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {};
    };
};

// Members' custom helmets, armour, vests and backpacks, one folder per member. Class names keep their old ARC/Airborne
// names so saved loadouts keep working. In the arsenal, Dawn's sit under Airborne, Atlas's under ARC and the rest under
// Customs. Dawn's jetpack stays with the other jetpacks (Backpacks). Rodeo's B1 sits under its own Droids category.
// This patch stays (empty) so missions made before the split, which name it, still load.
//
// New member: copy the closest folder (Violet for ARC armour and helmet) with its data folder of textures, rename the
// classes, texture files and their paths, and add
// their buttons to the Customs categories in Headgear\config.cpp and Uniforms\config.cpp
