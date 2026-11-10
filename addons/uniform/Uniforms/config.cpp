class CfgPatches {
    class solar_60th_uniform_Uniforms {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {};
    };
};

// ACE Arsenal Extended: every 60th uniform in one "Uniforms" entry, one category per role.
// Each uniform folder points its classes at a button here (XtdGearInfos)
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Uniforms {
            label = "Uniforms";
            author = "Caleb";
            options[] = { "ARC", "ARF", "Airborne", "Reservist", "Customs", "Droids" };

            class ARC {
                label = "ARC";
                values[] = { "ARC_Base", "ARC_Medic", "ARC_Engineer" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARC_Base { label = "Base"; description = "ARC Armour (Base)"; };
                class ARC_Medic { label = "Medic"; description = "ARC Armour (Medic)"; };
                class ARC_Engineer { label = "Engineer"; description = "ARC Armour (Engineer)"; };
            };
            // Caleb's (config in the Customs folder)
            class ARF {
                label = "ARF";
                values[] = { "ARF_Caleb" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARF_Caleb { label = "Caleb"; description = "ARF Armour (Caleb)"; };
            };
            class Airborne {
                label = "Airborne";
                values[] = { "ABN_Base", "ABN_Medic", "ABN_Engineer", "ABN_Dawn" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ABN_Base { label = "Base"; description = "Airborne Armour (Base)"; };
                class ABN_Medic { label = "Medic"; description = "Airborne Armour (Medic)"; };
                class ABN_Engineer { label = "Engineer"; description = "Airborne Armour (Engineer)"; };
                class ABN_Dawn { label = "Dawn"; description = "Dawn's Armour"; };
            };
            class Reservist {
                label = "Reservist";
                values[] = { "RES_Base", "RES_Medic", "RES_Engineer", "RES_NCO" };
                changeingame = 0;
                alwaysSelectable = 1;
                class RES_Base { label = "Base"; description = "Reservist Armour (Base)"; };
                class RES_Medic { label = "Medic"; description = "Reservist Armour (Medic)"; };
                class RES_Engineer { label = "Engineer"; description = "Reservist Armour (Engineer)"; };
                class RES_NCO { label = "NCO"; description = "Reservist Armour (NCO)"; };
            };
            // Members' custom armour (Customs folder). Dawn's sits under Airborne, Caleb's under ARF
            class Customs {
                label = "Customs";
                values[] = { "Violet", "Waffle", "Nik", "Atticus", "Vash" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Violet { label = "Violet"; description = "Violet's Armour"; };
                class Waffle { label = "Waffle"; description = "Waffle's Armour"; };
                class Nik { label = "Nik"; description = "Nik's Armour"; };
                class Atticus { label = "Atticus"; description = "Atticus's Armour"; };
                class Vash { label = "Vash"; description = "Vash's Armour"; };
            };
            // Members' custom droid outfits (Customs folder)
            class Droids {
                label = "Droids";
                values[] = { "B1_Rodeo" };
                changeingame = 0;
                alwaysSelectable = 1;
                class B1_Rodeo { label = "B1 (Rodeo)"; description = "Rodeo's B1 Battle Droid"; };
            };
        };
    };
};
