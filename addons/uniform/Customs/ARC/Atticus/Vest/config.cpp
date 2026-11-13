class CfgPatches {
    class solar_60th_uniform_Customs_Atticus_Vest {
        units[] = {};
        weapons[] = {"solar_60th_Vest_ARC_Atticus"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_ARC_Vest"};
    };
};

class CfgWeapons {
    // 60th (ARC\Vest)
    class solar_60th_Vest_ARC;

    // The ARC Vest (same protection, keeps the wrist rocket) in Atticus's textures
    class solar_60th_Vest_ARC_Atticus: solar_60th_Vest_ARC {
        displayName = "[60th] ARC Vest (Atticus)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\ARC\Atticus\Vest\data\60th_arc_attachment_2_atticus_co.paa", // Top
            "\z\solar_60th\addons\uniform\Customs\ARC\Atticus\Vest\data\60th_arc_attachment_1_atticus_co.paa" // Bottom
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_vest_arc_top.rvmat", // Top
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_vest_arc_bottom.rvmat" // Bottom
        };
    };
};

// ACE Arsenal Extended: "Custom Vests" (Customs\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Vest_ARC_Atticus    { model = "solar_60th_Vests_Customs"; ARC = "Atticus"; };
    };
};
