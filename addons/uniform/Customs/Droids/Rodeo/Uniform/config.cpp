class CfgPatches {
    class solar_60th_uniform_Customs_Rodeo_Uniform {
        units[] = {"solar_60th_Unit_B1_Rodeo"};
        weapons[] = {"solar_60th_Uniform_B1_Rodeo"};
        requiredVersion = 2.0;
        requiredAddons[] = {"ls_characters_droid"};
    };
};

// Legion Studios' B1 Battle Droid in Rodeo's textures
class CfgVehicles {
    // Legion Studios
    class ls_droid_b1;

    // The head is its own helmet (CfgWeapons below), the backpack stays LS's. Hidden from Eden and Zeus, worn through
    // the uniform below. LS droids are OPFOR models (modelSides 0, 3), so every side is allowed here or BLUFOR players
    // couldn't wear it
    class solar_60th_Unit_B1_Rodeo: ls_droid_b1 {
        scope = 1;
        scopeCurator = 1;
        author = "Caleb";
        displayName = "[60th] B1 Battle Droid (Rodeo)";
        uniformClass = "solar_60th_Uniform_B1_Rodeo";
        modelSides[] = {0, 1, 2, 3};
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Droids\Rodeo\Uniform\data\60th_b1_upper_rodeo_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Customs\Droids\Rodeo\Uniform\data\60th_b1_lower_rodeo_co.paa" // Lower
        };
    };
};

class CfgWeapons {
    // Legion Studios
    class ls_droidUniform_base;
    class ls_droidUniform_b1: ls_droidUniform_base {
        class ItemInfo;
    };

    // Keeps LS's B1 uniform item (container, weight, picture), with Rodeo's textures on the ground model
    class solar_60th_Uniform_B1_Rodeo: ls_droidUniform_b1 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] B1 Battle Droid (Rodeo)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Droids\Rodeo\Uniform\data\60th_b1_upper_rodeo_co.paa",
            "\z\solar_60th\addons\uniform\Customs\Droids\Rodeo\Uniform\data\60th_b1_lower_rodeo_co.paa"
        };
        class ItemInfo: ItemInfo {
            uniformClass = "solar_60th_Unit_B1_Rodeo";
        };
    };
};

// ACE Arsenal Extended: "Custom Uniforms" (Customs\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_B1_Rodeo { model = "solar_60th_Uniforms_Customs"; Droids = "Rodeo"; };
    };
};
