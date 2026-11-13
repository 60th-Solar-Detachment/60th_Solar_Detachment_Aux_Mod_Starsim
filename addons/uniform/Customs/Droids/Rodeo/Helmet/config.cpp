class CfgPatches {
    class solar_60th_uniform_Customs_Rodeo_Helmet {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_B1_Rodeo"};
        requiredVersion = 2.0;
        requiredAddons[] = {"ls_characters_droid"};
    };
};

// Rodeo's B1 Droid Head (Legion Studios). LS paints the head from the body's upper texture, so it uses
// Rodeo's upper from ..\Uniform\data
class CfgWeapons {
    // Legion Studios
    class ls_droidHelmet_b1;

    // LS paints the head from the body's upper texture, so it uses Rodeo's upper
    class solar_60th_Helmet_B1_Rodeo: ls_droidHelmet_b1 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] B1 Droid Head (Rodeo)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\Customs\Droids\Rodeo\Uniform\data\60th_b1_upper_rodeo_co.paa"};
    };
};

// ACE Arsenal Extended: "Custom Helmets" (Customs\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_B1_Rodeo  { model = "solar_60th_Helmets_Customs"; Droids = "Rodeo"; };
    };
};
