class CfgPatches {
    class solar_60th_uniform_Customs_Rodeo_Helmet {
        units[] = {};
        weapons[] = {"solar_60th_Helmet_B1_Rodeo"};
        requiredVersion = 2.0;
        requiredAddons[] = {"ls_characters_droid"};
    };
};

// Rodeo's B1 head (LS)
class CfgWeapons {
    // Legion Studios
    class ls_droidHelmet_b1;

    // LS uses the body's upper texture for the head
    class solar_60th_Helmet_B1_Rodeo: ls_droidHelmet_b1 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] B1 Droid Head (Rodeo)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\Customs\Droids\Rodeo\Uniform\data\60th_b1_upper_rodeo_co.paa"};
    };
};

// ACEAX custom helmets
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Helmet_B1_Rodeo  { model = "solar_60th_Helmets_Customs"; Droids = "Rodeo"; };
    };
};
