class CfgPatches {
    class solar_60th_uniform_Facewear_ARF {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_attachments"};
    };
};

class CfgGlasses {
    // Wolfpack Studios
    class wps_attachments_facewear_arf_faceplace;

    class solar_60th_Facewear_ARF_Flap: wps_attachments_facewear_arf_faceplace {
        scope = 2;
        author = "Caleb";
        displayName = "[60th] ARF Flap";
    };
};

// ACE Arsenal Extended: in the "Facewear" entry under Misc (defined in Facewear\Visors)
class XtdGearInfos {
    class CfgGlasses {
        class solar_60th_Facewear_ARF_Flap { model = "solar_60th_Facewear_Visors"; Misc = "ARF_Flap"; };
    };
};
