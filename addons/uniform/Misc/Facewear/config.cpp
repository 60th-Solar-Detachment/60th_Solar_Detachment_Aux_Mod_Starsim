class CfgPatches {
    class solar_60th_uniform_Misc_Facewear {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_attachments"};
    };
};

// cosmetic versions of the helmet attachments. working NVGs are in <Role>\NVG
class CfgGlasses {
    // Wolfpack Studios
    class wps_attachments_facewear_cc_nvg_p1_on;
    class wps_attachments_facewear_cc_nvg_p1_off;

    class solar_60th_Facewear_P1_Visor: wps_attachments_facewear_cc_nvg_p1_on {
        scope = 2;
        author = "Caleb";
        displayName = "[60th] P1 Visor";
        hiddenSelections[] = {"Camo"};
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\attachments\60th_nvg_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_nvg_p1.rvmat"};
    };
    class solar_60th_Facewear_P1_Visor_Flipped: wps_attachments_facewear_cc_nvg_p1_off {
        scope = 2;
        author = "Caleb";
        displayName = "[60th] P1 Visor (Flipped)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\data\attachments\60th_nvg_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_nvg_p1.rvmat"};
    };
};

// ACEAX: misc facewear
class XtdGearInfos {
    class CfgGlasses {
        class solar_60th_Facewear_P1_Visor         { model = "solar_60th_Facewear_Visors"; Misc = "P1"; };
        class solar_60th_Facewear_P1_Visor_Flipped { model = "solar_60th_Facewear_Visors"; Misc = "P1_Flipped"; };
    };
};
