class CfgPatches {
    class solar_60th_uniform_ARC_Facewear {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_attachments"};
    };
};

// Look-only versions of the helmet attachments, for the facewear slot, in the 60th textures from
// data\attachments. The working ones (night vision, thermal) are in <Role>\NVG
class CfgGlasses {
    // Wolfpack Studios
    class wps_attachments_facewear_cc_phase2_visor_1;
    class wps_attachments_facewear_cc_phase2_visor_2;
    class wps_attachments_facewear_cc_rangefinder_arc;

    class solar_60th_Facewear_CC_Visor1: wps_attachments_facewear_cc_phase2_visor_1 {
        scope = 2;
        author = "Caleb";
        displayName = "[60th] Commander Visor 1";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\attachments\60th_visor1_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_facewear_cc_visor1.rvmat"};
    };
    class solar_60th_Facewear_CC_Visor2: wps_attachments_facewear_cc_phase2_visor_2 {
        scope = 2;
        author = "Caleb";
        displayName = "[60th] Commander Visor 2";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\attachments\60th_visor2_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_facewear_cc_visor2.rvmat"};
    };
    class solar_60th_Facewear_Rangefinder: wps_attachments_facewear_cc_rangefinder_arc {
        scope = 2;
        author = "Caleb";
        displayName = "[60th] Rangefinder (Facewear)";
        hiddenSelections[] = {"camo"};
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\attachments\60th_rangefinder_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_facewear_rangefinder.rvmat"};
    };
};

// ACE Arsenal Extended: the ARC category of "Facewear" (Common\config.cpp)
class XtdGearInfos {
    class CfgGlasses {
        class solar_60th_Facewear_CC_Visor1        { model = "solar_60th_Facewear_Visors"; ARC = "CC1"; };
        class solar_60th_Facewear_CC_Visor2        { model = "solar_60th_Facewear_Visors"; ARC = "CC2"; };
        class solar_60th_Facewear_Rangefinder      { model = "solar_60th_Facewear_Visors"; ARC = "Rangefinder"; };
    };
};
