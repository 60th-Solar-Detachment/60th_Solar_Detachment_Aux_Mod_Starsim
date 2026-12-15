class CfgPatches {
    class solar_60th_uniform_Customs {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {};
    };
};

// Member customs, Customs\<Role>\<Member>\<Item> (e.g. Customs\ARF\Caleb\Helmet).
// Old patches + class names are kept so old missions/loadouts still work.
// Each one shows under its own "Custom ..." arsenal entry (Dawn's jetpack is in the normal one).
//
// New member: copy the closest folder (e.g. ARC\Violet), rename classes/patches/textures/paths, add their buttons below
// and set XtdGearInfos on their items (model = "solar_60th_Helmets_Customs"; ARC = "Name";)

// ACEAX, one "Custom ..." entry per tab
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Helmets_Customs {
            label = "Custom Helmets";
            author = "Caleb";
            options[] = { "ARF", "ARC", "Airborne", "Droids" };

            class ARF {
                label = "ARF";
                values[] = { "Caleb" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Caleb { label = "Caleb"; description = "ARF Helmet (Caleb)"; };
            };
            class ARC {
                label = "ARC";
                values[] = { "Atlas", "Atticus", "Violet" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Atlas   { label = "Atlas";   description = "ARC Helmet (Atlas)"; };
                class Atticus { label = "Atticus"; description = "ARC Helmet (Atticus)"; };
                class Violet  { label = "Violet";  description = "ARC Helmet (Violet)"; };
            };
            class Airborne {
                label = "Airborne";
                values[] = { "Cake", "Dawn" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Cake { label = "Cake"; description = "Airborne Helmet (Cake)"; };
                class Dawn { label = "Dawn"; description = "Airborne Helmet (Dawn)"; };
            };
            class Droids {
                label = "Droids";
                values[] = { "Rodeo" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Rodeo { label = "B1 (Rodeo)"; description = "B1 Droid Head (Rodeo)"; };
            };
        };

        class solar_60th_Uniforms_Customs {
            label = "Custom Uniforms";
            author = "Caleb";
            options[] = { "ARF", "ARC", "Airborne", "Droids" };

            class ARF {
                label = "ARF";
                values[] = { "Caleb" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Caleb { label = "Caleb"; description = "ARF Armour (Caleb)"; };
            };
            class ARC {
                label = "ARC";
                values[] = { "Atticus", "Violet" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Atticus { label = "Atticus"; description = "ARC Armour (Atticus)"; };
                class Violet  { label = "Violet";  description = "ARC Armour (Violet)"; };
            };
            class Airborne {
                label = "Airborne";
                values[] = { "Cake", "Dawn" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Cake { label = "Cake"; description = "Airborne Armour (Cake)"; };
                class Dawn { label = "Dawn"; description = "Airborne Armour (Dawn)"; };
            };
            class Droids {
                label = "Droids";
                values[] = { "Rodeo" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Rodeo { label = "B1 (Rodeo)"; description = "B1 Battle Droid (Rodeo)"; };
            };
        };

        class solar_60th_Vests_Customs {
            label = "Custom Vests";
            author = "Caleb";
            options[] = { "ARC" };

            class ARC {
                label = "ARC";
                values[] = { "Atticus", "Violet" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Atticus { label = "Atticus"; description = "ARC Vest (Atticus), level 3. Has the wrist rocket"; };
                class Violet  { label = "Violet";  description = "ARC Vest (Violet), level 3. Has the wrist rocket"; };
            };
        };

        class solar_60th_NVGs_Customs {
            label = "Custom NVG";
            author = "Caleb";
            options[] = { "ARC" };

            class ARC {
                label = "ARC";
                values[] = { "Atticus" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Atticus { label = "Atticus"; description = "Heavy Visor 3 (Atticus)"; };
            };
        };
    };

    class CfgVehicles {
        class solar_60th_Backpacks_Customs {
            label = "Custom Backpacks";
            author = "Caleb";
            options[] = { "ARC" };

            class ARC {
                label = "ARC";
                values[] = { "Atticus" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Atticus { label = "Atticus"; description = "Engineer Backpack (Atticus)"; };
            };
        };
    };

    class CfgGlasses {
        class solar_60th_Facewear_Customs {
            label = "Custom Facewear";
            author = "Caleb";
            options[] = { "ARF" };

            class ARF {
                label = "ARF";
                values[] = { "Caleb" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Caleb { label = "Caleb"; description = "ARF Flap (Caleb)"; };
            };
        };
    };
};
