class CfgPatches {
    class solar_60th_uniform_Uniforms_Airborne {
        units[] = {"solar_60th_Unit_Airborne_Base", "solar_60th_Unit_Airborne_Medic", "solar_60th_Unit_Airborne_Engineer", "solar_60th_Unit_Airborne_Dawn"};
        weapons[] = {"solar_60th_Uniform_Airborne_Base", "solar_60th_Uniform_Airborne_Medic", "solar_60th_Uniform_Airborne_Engineer", "solar_60th_Uniform_Airborne_Dawn"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_uniforms"};
    };
};

// The uniform item for a unit class below
#define ABN_UNIFORM_INFO(UNIT) \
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
    class solar_60th_Unit_Airborne: wps_uniforms_unit_P2 {
        scope = 1;
        scopeCurator = 1;
        author = "Caleb";
        displayName = "[60th] Clone (Airborne)";
    };
    class solar_60th_Unit_Airborne_Base: solar_60th_Unit_Airborne {
        uniformClass = "solar_60th_Uniform_Airborne_Base";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_abn_base_co.paa", // Upper
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_abn_base_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2\Phase2ArmorUndersuit_co.paa" // Undersuit
        };
    };
    class solar_60th_Unit_Airborne_Medic: solar_60th_Unit_Airborne {
        displayName = "[60th] Clone (Airborne Medic)";
        uniformClass = "solar_60th_Uniform_Airborne_Medic";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_abn_medic_co.paa", // Upper
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_abn_medic_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2\Phase2ArmorUndersuit_co.paa" // Undersuit
        };
    };
    class solar_60th_Unit_Airborne_Engineer: solar_60th_Unit_Airborne {
        displayName = "[60th] Clone (Airborne Engineer)";
        uniformClass = "solar_60th_Uniform_Airborne_Engineer";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_abn_engineer_co.paa", // Upper
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_abn_engineer_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2\Phase2ArmorUndersuit_co.paa" // Undersuit
        };
    };
    // Dawn's custom
    class solar_60th_Unit_Airborne_Dawn: solar_60th_Unit_Airborne {
        displayName = "[60th] Clone (Dawn)";
        uniformClass = "solar_60th_Uniform_Airborne_Dawn";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_dawn_co.paa", // Upper
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_dawn_co.paa", // Lower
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

    class solar_60th_Uniform_Airborne: wps_uniforms_uniform_P2 {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone Airborne Armour";
    };

    class solar_60th_Uniform_Airborne_Base: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Base)";
        ABN_UNIFORM_INFO("solar_60th_Unit_Airborne_Base");
    };
    class solar_60th_Uniform_Airborne_Medic: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Medic)";
        ABN_UNIFORM_INFO("solar_60th_Unit_Airborne_Medic");
    };
    class solar_60th_Uniform_Airborne_Engineer: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Engineer)";
        ABN_UNIFORM_INFO("solar_60th_Unit_Airborne_Engineer");
    };
    class solar_60th_Uniform_Airborne_Dawn: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Dawn)";
        ABN_UNIFORM_INFO("solar_60th_Unit_Airborne_Dawn");
    };
};

// ACE Arsenal Extended: one "Uniforms" entry for every uniform (Uniforms\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_Airborne_Base     { model = "solar_60th_Uniforms"; Airborne = "ABN_Base"; };
        class solar_60th_Uniform_Airborne_Medic    { model = "solar_60th_Uniforms"; Airborne = "ABN_Medic"; };
        class solar_60th_Uniform_Airborne_Engineer { model = "solar_60th_Uniforms"; Airborne = "ABN_Engineer"; };
        class solar_60th_Uniform_Airborne_Dawn     { model = "solar_60th_Uniforms"; Airborne = "ABN_Dawn"; };
    };
};
