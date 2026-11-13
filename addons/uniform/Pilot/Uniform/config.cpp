class CfgPatches {
    class solar_60th_uniform_Uniforms_Pilot {
        units[] = {"solar_60th_Unit_Pilot_Base"};
        weapons[] = {"solar_60th_Uniform_Pilot_Base"};
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_uniforms"};
    };
};

// Pilot armour on WPS's Phase 2 V2 model

// The uniform item for a unit class below
#define PILOT_UNIFORM_INFO(UNIT) \
    class ItemInfo: ItemInfo { \
        uniformModel = "-"; \
        uniformClass = UNIT; \
        uniformType = "Neopren"; \
        containerClass = "Supply200"; \
        mass = 15; \
    }

class CfgVehicles {
    // Wolfpack Studios
    class wps_uniforms_unit_P2V2;

    // One unit per texture, each worn through its own uniform below. Our upper and lower armour, WPS's
    // undersuit and materials
    class solar_60th_Unit_Pilot: wps_uniforms_unit_P2V2 {
        scope = 1;
        scopeCurator = 1;
        author = "Caleb";
        displayName = "[60th] Clone (Pilot)";
    };
    class solar_60th_Unit_Pilot_Base: solar_60th_Unit_Pilot {
        uniformClass = "solar_60th_Uniform_Pilot_Base";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\Pilot\Uniform\data\60th_uniform_upper_pilot_base_co.paa", // Upper
            "\z\solar_60th\addons\uniform\Pilot\Uniform\data\60th_uniform_lower_pilot_base_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2v2\Undersuit_co.paa" // Undersuit
        };
    };
};

class CfgWeapons {
    // Wolfpack Studios
    class wps_uniforms_uniform_Base;
    class wps_uniforms_uniform_P2V2: wps_uniforms_uniform_Base {
        class ItemInfo;
    };

    class solar_60th_Uniform_Pilot: wps_uniforms_uniform_P2V2 {
        scope = 1;
        scopeArsenal = 0;
        author = "Caleb";
        displayName = "[60th] Clone Pilot Armour";
    };

    class solar_60th_Uniform_Pilot_Base: solar_60th_Uniform_Pilot {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Pilot Armour (Base)";
        PILOT_UNIFORM_INFO("solar_60th_Unit_Pilot_Base");
    };
};

// ACE Arsenal Extended: one "Uniforms" entry for every uniform (Common\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_Pilot_Base { model = "solar_60th_Uniforms"; Pilot = "PLT_Base"; };
    };
};
