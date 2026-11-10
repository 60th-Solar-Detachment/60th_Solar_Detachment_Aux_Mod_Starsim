class CfgPatches {
    class solar_60th_uniform_Facewear_Visors {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_attachments"};
    };
};

// Look-only versions of the helmet attachments, for the facewear slot, in the 60th textures from NVGs\data. The working ones (night vision, thermal)
// are in NVGs\config.cpp
class CfgGlasses {
    // Wolfpack Studios
    class wps_attachments_facewear_cc_phase2_visor_1;
    class wps_attachments_facewear_cc_phase2_visor_2;
    class wps_attachments_facewear_cc_rangefinder_arc;
    class wps_attachments_facewear_cc_nvg_p1_off;
    class wps_attachments_facewear_cc_nvg_p1_on;

    class solar_60th_Facewear_CC_Visor1: wps_attachments_facewear_cc_phase2_visor_1 {
        scope = 2;
        author = "Caleb";
        displayName = "[60th] Commander Visor 1";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\NVGs\data\60th_visor1_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_facewear_cc_visor1.rvmat"};
    };
    class solar_60th_Facewear_CC_Visor2: wps_attachments_facewear_cc_phase2_visor_2 {
        scope = 2;
        author = "Caleb";
        displayName = "[60th] Commander Visor 2";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\NVGs\data\60th_visor2_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_facewear_cc_visor2.rvmat"};
    };
    class solar_60th_Facewear_Rangefinder: wps_attachments_facewear_cc_rangefinder_arc {
        scope = 2;
        author = "Caleb";
        displayName = "[60th] Rangefinder (Facewear)";
        hiddenSelections[] = {"camo"};
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\NVGs\data\60th_rangefinder_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_facewear_rangefinder.rvmat"};
    };
    class solar_60th_Facewear_P1_Visor_Flipped: wps_attachments_facewear_cc_nvg_p1_off {
        scope = 2;
        author = "Caleb";
        displayName = "[60th] P1 Visor (Flipped)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\NVGs\data\60th_nvg_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_nvg_p1.rvmat"};
    };
    class solar_60th_Facewear_P1_Visor: wps_attachments_facewear_cc_nvg_p1_on {
        scope = 2;
        author = "Caleb";
        displayName = "[60th] P1 Visor";
        hiddenSelections[] = {"Camo"};
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\NVGs\data\60th_nvg_base_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_nvg_p1.rvmat"};
    };
};

// ACE Arsenal Extended: every facewear in one "Facewear" entry, one category per role (the ARF Flaps are in
// Facewear\ARF and Customs, and point at ARF here)
class XtdGearModels {
    class CfgGlasses {
        class solar_60th_Facewear_Visors {
            label = "Facewear";
            author = "Caleb";
            options[] = { "ARC", "ARF", "Misc" };

            class ARC {
                label = "ARC";
                values[] = { "CC1", "CC2", "Rangefinder" };
                changeingame = 0;
                alwaysSelectable = 1;
                class CC1 { label = "Commander 1"; description = "Commander Visor 1"; };
                class CC2 { label = "Commander 2"; description = "Commander Visor 2"; };
                class Rangefinder { label = "Rangefinder"; description = "Rangefinder, look only"; };
            };
            class ARF {
                label = "ARF";
                values[] = { "ARF_Flap", "ARF_Caleb" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARF_Flap { label = "ARF Flap"; description = "ARF Flap"; };
                class ARF_Caleb { label = "Caleb"; description = "ARF Flap (Caleb)"; };
            };
            class Misc {
                label = "Misc";
                values[] = { "P1", "P1_Flipped" };
                changeingame = 0;
                alwaysSelectable = 1;
                class P1 { label = "P1 Visor"; description = "P1 Visor, down"; };
                class P1_Flipped { label = "P1 Visor (Flipped)"; description = "P1 Visor, flipped up"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgGlasses {
        class solar_60th_Facewear_CC_Visor1        { model = "solar_60th_Facewear_Visors"; ARC = "CC1"; };
        class solar_60th_Facewear_CC_Visor2        { model = "solar_60th_Facewear_Visors"; ARC = "CC2"; };
        class solar_60th_Facewear_Rangefinder      { model = "solar_60th_Facewear_Visors"; ARC = "Rangefinder"; };
        class solar_60th_Facewear_P1_Visor         { model = "solar_60th_Facewear_Visors"; Misc = "P1"; };
        class solar_60th_Facewear_P1_Visor_Flipped { model = "solar_60th_Facewear_Visors"; Misc = "P1_Flipped"; };
    };
};
