class CfgPatches {
    class solar_60th_uniform_Uniforms_ARF {
        units[] = {"solar_60th_Unit_Clone_ARF"};
        weapons[] = {"solar_60th_Uniform_Clone_ARF"};
        requiredVersion = 2.0;
        requiredAddons[] = {"Indecisive_Armoury_units"};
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
        class ItemInfo: UniformItem {
            uniformModel = "-";
            uniformClass = "solar_60th_Unit_Clone_ARF";
            uniformType = "Neopren";
            containerClass = "Supply200";
            mass = 15;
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
