class CfgPatches {
    class solar_60th_uniform_Headgear {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {};
    };
};

// ACE Arsenal Extended: every 60th helmet in one "Helmets" entry, one category per role.
// Each helmet folder points its classes at a button here (XtdGearInfos)
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Helmets {
            label = "Helmets";
            author = "Caleb";
            options[] = { "ARC", "ARF", "Airborne", "Reservist", "Misc" };

            class ARC {
                label = "ARC";
                values[] = { "ARC_Base", "ARC_Medic", "ARC_Engineer" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARC_Base { label = "Base"; description = "ARC Helmet (Base)"; };
                class ARC_Medic { label = "Medic"; description = "ARC Helmet (Medic)"; };
                class ARC_Engineer { label = "Engineer"; description = "ARC Helmet (Engineer)"; };
            };
            class ARF {
                label = "ARF";
                values[] = { "ARF" };
                changeingame = 0;
                alwaysSelectable = 1;
                class ARF { label = "ARF"; description = "ARF Helmet"; };
            };
            class Airborne {
                label = "Airborne";
                values[] = { "Airborne", "Dawn", "Medic", "ABN_Engineer" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Airborne { label = "Airborne"; description = "Airborne Helmet (Base)"; };
                class Dawn { label = "Dawn"; description = "Airborne Helmet (Dawn)"; };
                class Medic { label = "Medic"; description = "Airborne Helmet (Medic)"; };
                class ABN_Engineer { label = "Engineer"; description = "Airborne Helmet (Engineer)"; };            };
            class Reservist {
                label = "Reservist";
                values[] = { "RES_Base", "RES_Medic", "RES_Engineer", "RES_NCO" };
                changeingame = 0;
                alwaysSelectable = 1;
                class RES_Base { label = "Base"; description = "Reservist Helmet (Base)"; };
                class RES_Medic { label = "Medic"; description = "Reservist Helmet (Medic)"; };
                class RES_Engineer { label = "Engineer"; description = "Reservist Helmet (Engineer)"; };
                class RES_NCO { label = "NCO"; description = "Reservist Helmet (NCO)"; };
            };
            class Misc {
                label = "Misc";
                values[] = { "BARC", "Engineer", "Pilot", "Tanker", "Phase1", "Phase2" };
                changeingame = 0;
                alwaysSelectable = 1;
                class BARC { label = "BARC"; description = "BARC Helmet"; };
                class Engineer { label = "Engineer"; description = "Engineer Helmet"; };
                class Pilot { label = "Pilot"; description = "Pilot Helmet"; };
                class Tanker { label = "Tanker"; description = "Tanker Helmet"; };
                class Phase1 { label = "Phase 1"; description = "Phase 1 Helmet"; };
                class Phase2 { label = "Phase 2"; description = "Phase 2 Helmet"; };
            };
        };
    };
};
