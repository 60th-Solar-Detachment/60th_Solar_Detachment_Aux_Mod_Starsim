class CfgPatches {
    class solar_60th_uniform_Customs_Caleb_Facewear {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Facewear_ARF"};
    };
};

class CfgGlasses {
    // 60th (ARF\Facewear)
    class solar_60th_Facewear_ARF_Flap;

    class solar_60th_Facewear_ARF_Flap_Caleb: solar_60th_Facewear_ARF_Flap {
        scope = 2;
        displayName = "[60th] ARF Flap (Caleb)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\ARF\Caleb\Facewear\data\60th_facewear_arf_caleb_co.paa"
        };
    };
};

// ACE Arsenal Extended: "Custom Facewear" (Customs\config.cpp)
class XtdGearInfos {
    class CfgGlasses {
        class solar_60th_Facewear_ARF_Flap_Caleb { model = "solar_60th_Facewear_Customs"; ARF = "Caleb"; };
    };
};
