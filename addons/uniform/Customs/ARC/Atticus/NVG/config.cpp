class CfgPatches {
    class solar_60th_uniform_Customs_Atticus_NVG {
        units[] = {};
        weapons[] = {"solar_60th_NVG_HeavyVisor3_Atticus"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_attachments"};
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_attachments_nvg_commandvisor_3;

    // WPS's Command Visor 3 in Atticus's texture, with night vision and thermal like the other 60th NVGs
    class solar_60th_NVG_HeavyVisor3_Atticus: wps_attachments_nvg_commandvisor_3 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Heavy Visor 3 (Atticus)";
        hiddenSelectionsTextures[] = {"\z\solar_60th\addons\uniform\Customs\ARC\Atticus\NVG\data\60th_nvg_atticus_co.paa"};
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_nvg_ccvisor3.rvmat"};
        modelOptics = "";
        ace_nightvision_border = "";
        visionMode[] = {"Normal", "NVG", "TI"};
        thermalMode[] = {0};
    };
};

// ACE Arsenal Extended: "Custom NVG" (Customs\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_NVG_HeavyVisor3_Atticus { model = "solar_60th_NVGs_Customs"; ARC = "Atticus"; };
    };
};
