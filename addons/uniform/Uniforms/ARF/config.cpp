class CfgPatches {
    class solar_60th_uniform_Uniforms_ARF {
        units[] = {"solar_60th_Unit_Clone_ARF", "solar_60th_Unit_Clone_ARF_AC"};
        weapons[] = {"solar_60th_Uniform_Clone_ARF", "solar_60th_Uniform_Clone_ARF_AC"};
        requiredVersion = 2.0;
        requiredAddons[] = {"Indecisive_Armoury_units", "ls_activecamo"};
    };
};

class CfgVehicles {
    // Indecisive Armoury
    class IDA_Clone_DC15s;

    // No texture override, keeps IDA's base clone texture
    class solar_60th_Unit_Clone_ARF: IDA_Clone_DC15s {
        scope = 1;
        displayName = "[60th] Clone (ARF)";
        uniformClass = "solar_60th_Uniform_Clone_ARF";
    };

    // Active Camo version: blank textures + LS's active camo material
    class solar_60th_Unit_Clone_ARF_AC: solar_60th_Unit_Clone_ARF {
        scope = 1;
        uniformClass = "solar_60th_Uniform_Clone_ARF_AC";
        hiddenSelectionsTextures[] = {
            "\ls\core\addons\data\textures\blank_ca.paa", // Upper Body
            "\ls\core\addons\data\textures\blank_ca.paa"  // Lower Body
        };
        hiddenSelectionsMaterials[] = {
            "\ls\core\addons\data\materials\activeCamo.rvmat", // Upper Body
            "\ls\core\addons\data\materials\activeCamo.rvmat"  // Lower Body
        };
    };
};

class CfgWeapons {
    // Indecisive Armoury
    class IDA_Clone_Uniform;
    class UniformItem;

    class solar_60th_Uniform_ARF: IDA_Clone_Uniform {
        scope = 1;
        scopeArsenal = 0;
        displayName = "[60th] Clone ARF Armour";
    };

    class solar_60th_Uniform_Clone_ARF: solar_60th_Uniform_ARF {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARF Armour (Base)";
        ls_activeCamo_camoItem = "solar_60th_Uniform_Clone_ARF_AC"; // LS active camo version
        class ItemInfo: UniformItem {
            uniformModel = "-";
            uniformClass = "solar_60th_Unit_Clone_ARF";
            uniformType = "Neopren";
            containerClass = "Supply200";
            mass = 15;
        };
    };

    // Swapped in by LS when active camo is enabled, Scop 1 keeps it out of the arsenal
    class solar_60th_Uniform_Clone_ARF_AC: solar_60th_Uniform_Clone_ARF {
        scope = 1;
        scopeArsenal = 0;
        ls_activeCamo_camouflageCoef = 0.1; // LS Active Camo Intensity
        class ItemInfo: ItemInfo {
            uniformClass = "solar_60th_Unit_Clone_ARF_AC";
        };
    };
};

// ACE Arsenal Extended: collapses every ARF armour texture into one "ARF Armour" entry
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Uniforms_ARF {
            label = "ARF Armour";
            author = "Caleb";
            options[] = { "Standard" };

            class Standard {
                label = "Standard";
                values[] = { "Base" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Base { label = "Base"; description = "Standard ARF Armour"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_Clone_ARF { model = "solar_60th_Uniforms_ARF"; Standard = "Base"; };
    };
};
