class CfgPatches {
    class solar_60th_uniform_Customs_Atticus_Backpack {
        units[] = {"solar_60th_Backpack_Engineer_Atticus"};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Universal_Backpack"};
    };
};

class CfgVehicles {
    // 60th (Universal\Backpack)
    class solar_60th_Backpack_Engineer;

    // The Engineer Backpack (same capacity and radio) in Atticus's textures
    class solar_60th_Backpack_Engineer_Atticus: solar_60th_Backpack_Engineer {
        displayName = "[60th] Engineer Backpack (Atticus)";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Customs\ARC\Atticus\Backpack\data\60th_backpack_atticus_co.paa", // Pack
            "\z\solar_60th\addons\uniform\Customs\ARC\Atticus\Backpack\data\60th_backpack_accessories_atticus_co.paa" // Pouches and attachments
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_backpack_engineer.rvmat", // Pack
            "\z\wps\addons\backpacks\data\engi\VoidBackpackBags.rvmat" // Pouches and attachments (WPS's)
        };
    };
};

// ACE Arsenal Extended: "Custom Backpacks" (Customs\config.cpp)
class XtdGearInfos {
    class CfgVehicles {
        class solar_60th_Backpack_Engineer_Atticus { model = "solar_60th_Backpacks_Customs"; ARC = "Atticus"; };
    };
};
