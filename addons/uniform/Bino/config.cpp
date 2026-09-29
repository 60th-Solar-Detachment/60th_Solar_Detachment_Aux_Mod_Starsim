class CfgPatches {
    class solar_60th_uniform_Binoculars {
        units[] = {};
        weapons[] = {"solar_60th_Electrobinoculars"};
        requiredVersion = 2.02;
        requiredAddons[] = {"ls_characters_clone"};
    };
};

class CfgWeapons {
    // Legion Studios
    class ls_clone_electrobinoculars;

    class solar_60th_Electrobinoculars: ls_clone_electrobinoculars {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Electrobinoculars";
        descriptionShort = "Clone Electrobinoculars with night vision and thermal vision.";
    };
};
