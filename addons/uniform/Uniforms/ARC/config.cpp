class CfgPatches {
    class solar_60th_uniform_Uniforms_ARC {
        units[] = {"solar_60th_Unit_Clone_ARC", "solar_60th_Unit_Clone_ARC_Medic"};
        weapons[] = {"solar_60th_Uniform_Clone_ARC", "solar_60th_Uniform_Clone_ARC_Medic"};
        requiredVersion = 2.0;
        requiredAddons[] = {"Indecisive_Armoury_units"};
    };
};

class CfgVehicles {
    // Indecisive Armoury
    class IDA_Clone_DC15s;

    class solar_60th_Unit_Clone_ARC: IDA_Clone_DC15s {
        scope = 1;
        displayName = "[60th] Clone (ARC)";
        uniformClass = "solar_60th_Uniform_Clone_ARC";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_arc_base_co.paa", // Upper Body
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_arc_base_co.paa" // Lower Body
        };
    };

    class solar_60th_Unit_Clone_ARC_Medic: IDA_Clone_DC15s {
        scope = 1;
        displayName = "[60th] Clone (ARC Medic)";
        uniformClass = "solar_60th_Uniform_Clone_ARC_Medic";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_arc_medic_co.paa", // Upper Body
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_arc_medic_co.paa" // Lower Body
        };
    };
};

class CfgWeapons {
    // Indecisive Armoury
    class IDA_Clone_Uniform;
    class UniformItem;

    class solar_60th_Uniform_ARC: IDA_Clone_Uniform {
        scope = 1;
        scopeArsenal = 0;
        displayName = "[60th] Clone ARC Armour";
    };

    class solar_60th_Uniform_Clone_ARC: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Armour (Base)";
        class ItemInfo: UniformItem {
            uniformModel = "-";
            uniformClass = "solar_60th_Unit_Clone_ARC";
            uniformType = "Neopren";
            containerClass = "Supply200";
            mass = 15;
        };
    };

    class solar_60th_Uniform_Clone_ARC_Medic: solar_60th_Uniform_ARC {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone ARC Armour (Medic)";
        class ItemInfo: UniformItem {
            uniformModel = "-";
            uniformClass = "solar_60th_Unit_Clone_ARC_Medic";
            uniformType = "Neopren";
            containerClass = "Supply200";
            mass = 15;
        };
    };
};

// ACE Arsenal Extended: collapses every ARC armour texture into one "ARC Armour" entry
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Uniforms_ARC {
            label = "ARC Armour";
            author = "Caleb";
            options[] = { "Standard" };

            class Standard {
                label = "Standard";
                values[] = { "Base", "Medic" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Base { label = "Base"; description = "Standard ARC Armour"; };
                class Medic { label = "Medic"; description = "ARC Medic Armour"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_Clone_ARC { model = "solar_60th_Uniforms_ARC"; Standard = "Base"; };
        class solar_60th_Uniform_Clone_ARC_Medic { model = "solar_60th_Uniforms_ARC"; Standard = "Medic"; };
    };
};
