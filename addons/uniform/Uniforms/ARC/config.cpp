class CfgPatches {
    class solar_60th_uniform_Uniforms_ARC {
        units[] = {"solar_60th_Unit_ARC_Base", "solar_60th_Unit_ARC_Medic", "solar_60th_Unit_ARC_Engineer"};
        weapons[] = {"solar_60th_Uniform_ARC_Base", "solar_60th_Uniform_ARC_Medic", "solar_60th_Uniform_ARC_Engineer"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_uniforms"};
    };
};

// The uniform item for a unit class below
#define ARC_UNIFORM_INFO(UNIT) \
    class ItemInfo: ItemInfo { \
        uniformModel = "-"; \
        uniformClass = UNIT; \
        uniformType = "Neopren"; \
        containerClass = "Supply200"; \
        mass = 15; \
    }

class CfgVehicles {
    // Wolfpack Studios
    class wps_uniforms_unit_Arc;

    // One unit per texture, each worn through its own uniform below. Our upper and lower armour, WPS's undersuit.
    // Custom ARC armour is in Customs
    class solar_60th_Unit_ARC: wps_uniforms_unit_Arc {
        scope = 1;
        scopeCurator = 1;
        author = "Caleb";
        displayName = "[60th] Clone (ARC)";
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ARCArmorUpper.rvmat", // Upper
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ARCArmorLower.rvmat", // Lower
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ARCArmorUndersuit.rvmat" // Undersuit
        };
    };
    class solar_60th_Unit_ARC_Base: solar_60th_Unit_ARC {
        uniformClass = "solar_60th_Uniform_ARC_Base";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Uniforms\ARC\data\60th_uniform_upper_arc_base_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Uniforms\ARC\data\60th_uniform_lower_arc_base_co.paa", // Lower
            "\z\wps\addons\uniforms\data\arc\Phase2ARCArmorUndersuit_co.paa" // Undersuit
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_upper_arc.rvmat", // Upper
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_lower_arc.rvmat", // Lower
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ARCArmorUndersuit.rvmat" // Undersuit
        };
    };
    class solar_60th_Unit_ARC_Medic: solar_60th_Unit_ARC {
        displayName = "[60th] Clone (ARC Medic)";
        uniformClass = "solar_60th_Uniform_ARC_Medic";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Uniforms\ARC\data\60th_uniform_upper_arc_medic_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Uniforms\ARC\data\60th_uniform_lower_arc_medic_co.paa", // Lower
            "\z\wps\addons\uniforms\data\arc\Phase2ARCArmorUndersuit_co.paa" // Undersuit
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_upper_arc.rvmat", // Upper
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_lower_arc.rvmat", // Lower
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ARCArmorUndersuit.rvmat" // Undersuit
        };
    };
    class solar_60th_Unit_ARC_Engineer: solar_60th_Unit_ARC {
        displayName = "[60th] Clone (ARC Engineer)";
        uniformClass = "solar_60th_Uniform_ARC_Engineer";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Uniforms\ARC\data\60th_uniform_upper_arc_engineer_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Uniforms\ARC\data\60th_uniform_lower_arc_engineer_co.paa", // Lower
            "\z\wps\addons\uniforms\data\arc\Phase2ARCArmorUndersuit_co.paa" // Undersuit
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_upper_arc.rvmat", // Upper
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_lower_arc.rvmat", // Lower
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ARCArmorUndersuit.rvmat" // Undersuit
        };
    };

};

class CfgWeapons {
    // Wolfpack Studios
    class wps_uniforms_uniform_Base;
    class wps_uniforms_uniform_ARC: wps_uniforms_uniform_Base {
        class ItemInfo;
    };

    class solar_60th_Uniform_ARC: wps_uniforms_uniform_ARC {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone Phase 2 ARC Armour";
    };

    class solar_60th_Uniform_ARC_Base: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 ARC Armour (Base)";
        ARC_UNIFORM_INFO("solar_60th_Unit_ARC_Base");
    };
    class solar_60th_Uniform_ARC_Medic: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 ARC Armour (Medic)";
        ARC_UNIFORM_INFO("solar_60th_Unit_ARC_Medic");
    };
    class solar_60th_Uniform_ARC_Engineer: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Phase 2 ARC Armour (Engineer)";
        ARC_UNIFORM_INFO("solar_60th_Unit_ARC_Engineer");
    };

};

// ACE Arsenal Extended: one "Uniforms" entry for every uniform (Uniforms\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_ARC_Base     { model = "solar_60th_Uniforms"; ARC = "ARC_Base"; };
        class solar_60th_Uniform_ARC_Medic    { model = "solar_60th_Uniforms"; ARC = "ARC_Medic"; };
        class solar_60th_Uniform_ARC_Engineer { model = "solar_60th_Uniforms"; ARC = "ARC_Engineer"; };
    };
};
