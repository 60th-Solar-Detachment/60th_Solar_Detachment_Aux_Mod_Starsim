class CfgPatches {
    class solar_60th_uniform_Uniforms_ARF {
        units[] = {"solar_60th_Unit_ARF_Base"};
        weapons[] = {"solar_60th_Uniform_ARF_Base"};
        requiredVersion = 2.0;
        requiredAddons[] = {"solar_60th_uniform_Uniforms_Airborne"};
    };
};

// The uniform item for a unit class below
#define ARF_UNIFORM_INFO(UNIT) \
    class ItemInfo: ItemInfo { \
        uniformModel = "-"; \
        uniformClass = UNIT; \
        uniformType = "Neopren"; \
        containerClass = "Supply200"; \
        mass = 15; \
    }

class CfgVehicles {
    // 60th (Airborne\Uniform: the P2 armour base)
    class solar_60th_Unit_Airborne;

    // ARF armour on the 60th P2 armour base. Our upper and lower on the plastoid material, WPS's undersuit.
    // Caleb's is in Customs\ARF\Caleb
    class solar_60th_Unit_ARF_Base: solar_60th_Unit_Airborne {
        displayName = "[60th] Clone (ARF)";
        uniformClass = "solar_60th_Uniform_ARF_Base";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\ARF\Uniform\data\60th_uniform_upper_arf_base_co.paa", // Upper
            "\z\solar_60th\addons\uniform\ARF\Uniform\data\60th_uniform_lower_arf_base_co.paa", // Lower
            "\z\wps\addons\uniforms\data\phase2\Phase2ArmorUndersuit_co.paa" // Undersuit
        };
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_upper_phase2.rvmat", // Upper
            "\z\solar_60th\addons\uniform\Customs\rvmat\plastoid_uniform_lower_phase2.rvmat", // Lower
            "\z\solar_60th\addons\uniform\data\thermal\Phase2ArmorUndersuit.rvmat" // Undersuit
        };
    };
};

class CfgWeapons {
    // 60th (Airborne\Uniform: the P2 armour base)
    class wps_uniforms_uniform_P2;
    class solar_60th_Uniform_Airborne: wps_uniforms_uniform_P2 {
        class ItemInfo;
    };

    class solar_60th_Uniform_ARF_Base: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARF Armour (Base)";
        ARF_UNIFORM_INFO("solar_60th_Unit_ARF_Base");
    };
};

// ACE Arsenal Extended: one "Uniforms" entry for every uniform (Common\config.cpp)
class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_ARF_Base { model = "solar_60th_Uniforms"; ARF = "ARF_Base"; };
    };
};
