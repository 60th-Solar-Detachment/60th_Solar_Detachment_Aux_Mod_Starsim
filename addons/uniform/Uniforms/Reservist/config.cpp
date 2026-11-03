class CfgPatches {
    class solar_60th_uniform_Uniforms_Reservist {
        units[] = {"solar_60th_Unit_P2_Base", "solar_60th_Unit_P2_Medic", "solar_60th_Unit_P2_Engineer", "solar_60th_Unit_P2_NCO"};
        weapons[] = {"solar_60th_Uniform_P2_Base", "solar_60th_Uniform_P2_Medic", "solar_60th_Uniform_P2_Engineer", "solar_60th_Uniform_P2_NCO"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_uniforms"};
    };
};

// Reservist armour (Phase 2). Class names stay P2 so saved loadouts and units keep working

// The uniform item for a unit class below
#define P2_UNIFORM_INFO(UNIT) \
    class ItemInfo: ItemInfo { \
        uniformModel = "-"; \
        uniformClass = UNIT; \
        uniformType = "Neopren"; \
        containerClass = "Supply200"; \
        mass = 15; \
    }

class CfgVehicles {
    // Wolfpack Studios
    class wps_uniforms_unit_P2;

    // One unit per texture, each worn through its own uniform below. Our upper and lower armour, WPS's undersuit
    class solar_60th_Unit_P2: wps_uniforms_unit_P2 {
        scope = 1;
        scopeCurator = 1;
        author = "Caleb";
        displayName = "[60th] Clone (Reservist)";
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ArmorUpper.rvmat", // Upper
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ArmorLower.rvmat", // Lower
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ArmorUndersuit.rvmat" // Undersuit
        };
    };
    class solar_60th_Unit_P2_Base: solar_60th_Unit_P2 {
        uniformClass = "solar_60th_Uniform_P2_Base";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Uniforms\Reservist\data\60th_uniform_upper_res_base_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Uniforms\Reservist\data\60th_uniform_lower_res_base_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2\Phase2ArmorUndersuit_co.paa" // Undersuit
        };
    };
    class solar_60th_Unit_P2_Medic: solar_60th_Unit_P2 {
        displayName = "[60th] Clone (Reservist Medic)";
        uniformClass = "solar_60th_Uniform_P2_Medic";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Uniforms\Reservist\data\60th_uniform_upper_res_medic_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Uniforms\Reservist\data\60th_uniform_lower_res_medic_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2\Phase2ArmorUndersuit_co.paa" // Undersuit
        };
    };
    class solar_60th_Unit_P2_Engineer: solar_60th_Unit_P2 {
        displayName = "[60th] Clone (Reservist Engineer)";
        uniformClass = "solar_60th_Uniform_P2_Engineer";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Uniforms\Reservist\data\60th_uniform_upper_res_engineer_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Uniforms\Reservist\data\60th_uniform_lower_res_engineer_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2\Phase2ArmorUndersuit_co.paa" // Undersuit
        };
    };
    class solar_60th_Unit_P2_NCO: solar_60th_Unit_P2 {
        displayName = "[60th] Clone (Reservist NCO)";
        uniformClass = "solar_60th_Uniform_P2_NCO";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Uniforms\Reservist\data\60th_uniform_upper_res_nco_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Uniforms\Reservist\data\60th_uniform_lower_res_nco_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2\Phase2ArmorUndersuit_co.paa" // Undersuit
        };
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_uniforms_uniform_Base;
    class wps_uniforms_uniform_P2: wps_uniforms_uniform_Base {
        class ItemInfo;
    };

    class solar_60th_Uniform_P2: wps_uniforms_uniform_P2 {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone Reservist Armour";
    };

    class solar_60th_Uniform_P2_Base: solar_60th_Uniform_P2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Reservist Armour (Base)";
        P2_UNIFORM_INFO("solar_60th_Unit_P2_Base");
    };
    class solar_60th_Uniform_P2_Medic: solar_60th_Uniform_P2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Reservist Armour (Medic)";
        P2_UNIFORM_INFO("solar_60th_Unit_P2_Medic");
    };
    class solar_60th_Uniform_P2_Engineer: solar_60th_Uniform_P2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Reservist Armour (Engineer)";
        P2_UNIFORM_INFO("solar_60th_Unit_P2_Engineer");
    };
    class solar_60th_Uniform_P2_NCO: solar_60th_Uniform_P2 {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Reservist Armour (NCO)";
        P2_UNIFORM_INFO("solar_60th_Unit_P2_NCO");
    };
};

// ACE Arsenal Extended: one "Uniforms" entry for every uniform (Uniforms\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_P2_Base     { model = "solar_60th_Uniforms"; Reservist = "RES_Base"; };
        class solar_60th_Uniform_P2_Medic    { model = "solar_60th_Uniforms"; Reservist = "RES_Medic"; };
        class solar_60th_Uniform_P2_Engineer { model = "solar_60th_Uniforms"; Reservist = "RES_Engineer"; };
        class solar_60th_Uniform_P2_NCO      { model = "solar_60th_Uniforms"; Reservist = "RES_NCO"; };
    };
};
