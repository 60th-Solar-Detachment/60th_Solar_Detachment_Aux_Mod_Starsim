class CfgPatches {
    class solar_60th_uniform_Customs_Rodeo {
        units[] = {"solar_60th_Unit_B1_Rodeo"};
        weapons[] = {"solar_60th_Helmet_B1_Rodeo", "solar_60th_Uniform_B1_Rodeo"};
        requiredVersion = 2.0;
        requiredAddons[] = {"ls_characters_droid"}; // Legion Studios B1
    };
};

// Rodeo: Legion Studios' B1 Battle Droid in Rodeo's textures, under its own Droids category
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
            "\z\solar_60th\addons\uniform\Customs\Rodeo\data\60th_b1_upper_rodeo_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Customs\Rodeo\data\60th_b1_lower_rodeo_co.paa" // Lower
        };
    };
};

class CfgWeapons {
    // Legion Studios
    class ls_droidHelmet_b1;
    class ls_droidUniform_base;
    class ls_droidUniform_b1: ls_droidUniform_base {
        class ItemInfo;
    };

    // LS paints the head from the body's upper texture, so it uses Rodeo's upper
    class solar_60th_Helmet_B1_Rodeo: ls_droidHelmet_b1 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] B1 Droid Head (Rodeo)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\Customs\Rodeo\data\60th_b1_upper_rodeo_co.paa"};
    };
    // Keeps LS's B1 uniform item (container, weight, picture), with Rodeo's textures on the ground model
    class solar_60th_Uniform_B1_Rodeo: ls_droidUniform_b1 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] B1 Battle Droid (Rodeo)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\Rodeo\data\60th_b1_upper_rodeo_co.paa",
            "\z\solar_60th\addons\uniform\Customs\Rodeo\data\60th_b1_lower_rodeo_co.paa"
        };
        class ItemInfo: ItemInfo {
            uniformClass = "solar_60th_Unit_B1_Rodeo";
        };
    };
};

// ACE Arsenal Extended: the Droids category of "Helmets" and "Uniforms"
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_B1_Rodeo  { model = "solar_60th_Helmets"; Droids = "B1_Rodeo"; };
        class solar_60th_Uniform_B1_Rodeo { model = "solar_60th_Uniforms"; Droids = "B1_Rodeo"; };
    };
};
