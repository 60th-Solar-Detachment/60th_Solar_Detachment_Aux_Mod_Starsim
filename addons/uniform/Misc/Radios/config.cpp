class CfgPatches {
    class solar_60th_uniform_Radios {
        units[] = {};
        weapons[] = {"solar_60th_Radio_CWP8"};
        requiredVersion = 2.02;
        requiredAddons[] = {"ls_radios"};
    };
};

class CfgWeapons {
    // Legion Studios
    class ls_radios_cwp8;

    class solar_60th_Radio_CWP8: ls_radios_cwp8 {
        author = "Caleb";
        displayName = "[60th] CWP-8";
        descriptionShort = "Clone Wrist Panel";
        ace_arsenal_uniqueBase = "solar_60th_Radio_CWP8";
        // TFAR hands out solar_60th_Radio_CWP8_1 to _1000 (defined in TFAR/config.cpp)
        tf_parent = "solar_60th_Radio_CWP8";
    };
};
