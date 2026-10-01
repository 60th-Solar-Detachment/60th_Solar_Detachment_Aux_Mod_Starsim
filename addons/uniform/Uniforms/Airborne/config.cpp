class CfgPatches {
    class solar_60th_uniform_Uniforms_Airborne {
        units[] = {"solar_60th_Unit_Clone_Airborne", "solar_60th_Unit_Clone_Airborne_Medic", "solar_60th_Unit_Clone_dawn"};
        weapons[] = {"solar_60th_Uniform_Clone_Airborne", "solar_60th_Uniform_Clone_Airborne_Medic", "solar_60th_Uniform_Clone_dawn"};
        requiredVersion = 2.0;
        requiredAddons[] = {"Indecisive_Armoury_units"};
    };
};

class CfgVehicles {
    // Indecisive Armoury
    class IDA_Clone_DC15s;

    class solar_60th_Unit_Clone_Airborne: IDA_Clone_DC15s {
        scope = 1;
        displayName = "[60th] Clone (Airborne)";
        uniformClass = "solar_60th_Uniform_Clone_Airborne";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_airborne_base_co.paa", // Upper Body
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_airborne_base_co.paa" // Lower Body
        };
    };

    class solar_60th_Unit_Clone_Airborne_Medic: IDA_Clone_DC15s {
        scope = 1;
        displayName = "[60th] Clone (Airborne Medic)";
        uniformClass = "solar_60th_Uniform_Clone_Airborne_Medic";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_airborne_medic_co.paa", // Upper Body
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_airborne_medic_co.paa" // Lower Body
        };
    };

    class solar_60th_Unit_Clone_dawn: IDA_Clone_DC15s {
        scope = 1;
        displayName = "[60th] Clone (Dawn)";
        uniformClass = "solar_60th_Uniform_Clone_dawn";
        hiddenSelectionsTextures[] = {
            "\z\solar_60th\addons\uniform\data\60_uniform_upper_dawn_co.paa", // Upper Body
            "\z\solar_60th\addons\uniform\data\60_uniform_lower_dawn_co.paa" // Lower Body
        };
    };
};

class CfgWeapons {
    // Indecisive Armoury
    class IDA_Clone_Uniform;
    class UniformItem;

    class solar_60th_Uniform_Airborne: IDA_Clone_Uniform {
        scope = 1;
        scopeArsenal = 0;
        displayName = "[60th] Clone Airborne Armour";
    };

    class solar_60th_Uniform_Clone_Airborne: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Base)";
        class ItemInfo: UniformItem {
            uniformModel = "-";
            uniformClass = "solar_60th_Unit_Clone_Airborne";
            uniformType = "Neopren";
            containerClass = "Supply200";
            mass = 15;
        };
    };

    class solar_60th_Uniform_Clone_Airborne_Medic: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Medic)";
        class ItemInfo: UniformItem {
            uniformModel = "-";
            uniformClass = "solar_60th_Unit_Clone_Airborne_Medic";
            uniformType = "Neopren";
            containerClass = "Supply200";
            mass = 15;
        };
    };

    class solar_60th_Uniform_Clone_dawn: solar_60th_Uniform_Airborne {
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Clone Airborne Armour (Dawn)";
        class ItemInfo: UniformItem {
            uniformModel = "-";
            uniformClass = "solar_60th_Unit_Clone_dawn";
            uniformType = "Neopren";
            containerClass = "Supply200";
            mass = 15;
        };
    };
};

// ACE Arsenal Extended: collapses every Airborne armour texture into one "Airborne Armour" entry
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Uniforms_Airborne {
            label = "Airborne Armour";
            author = "Caleb";
            options[] = { "Standard", "Customs" };

            class Standard {
                label = "Standard";
                values[] = { "Base", "Medic" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Base { label = "Base"; description = "Standard Airborne Armour"; };
                class Medic { label = "Medic"; description = "Airborne Medic Armour"; };
            };
            class Customs {
                label = "Customs";
                values[] = { "Dawn" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Dawn { label = "Dawn"; description = "Custom Airborne Armour"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Uniform_Clone_Airborne { model = "solar_60th_Uniforms_Airborne"; Standard = "Base"; };
        class solar_60th_Uniform_Clone_Airborne_Medic { model = "solar_60th_Uniforms_Airborne"; Standard = "Medic"; };
        class solar_60th_Uniform_Clone_dawn { model = "solar_60th_Uniforms_Airborne"; Customs = "Dawn"; };
    };
};
