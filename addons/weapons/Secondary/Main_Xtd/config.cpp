class CfgPatches {
    class solar_60th_weapons_Secondary_Xtd {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {};
    };
};

// ACE Arsenal Extended: collapses every sidearm in Secondary/ into one "Sidearms" entry
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Weapons_Secondary {
            label = "Sidearms";
            author = "Caleb";
            options[] = { "Sidearm", "Knife" };

            class Sidearm {
                label = "Sidearm";
                values[] = { "DC_17S", "DC_15SA", "DC_17S_Dual", "Clone_Knife", "VibroKnife" };
                changeingame = 0;
                alwaysSelectable = 1;
                class DC_17S { label = "DC-17S"; description = "Clone Blaster Pistol"; };
                class DC_15SA { label = "DC-15SA"; description = "Special Sidearm"; };
                class DC_17S_Dual { label = "DC-17S Dual"; description = "Clone Blaster Pistol (Dual)"; };
            };

            class Knife {
                label = "Knife";
                values[] = { "Clone_Knife", "VibroKnife" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Clone_Knife { label = "Clone Knife"; description = "Clone Knife"; };
                class VibroKnife { label = "Vibro Knife"; description = "Vibro Knife"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_DC17S  { model = "solar_60th_Weapons_Secondary"; Sidearm = "DC_17S"; };
        class solar_60th_DC15SA { model = "solar_60th_Weapons_Secondary"; Sidearm = "DC_15SA"; };
        class solar_60th_DC17S_Dual { model = "solar_60th_Weapons_Secondary"; Sidearm = "DC_17S_Dual"; };
        class solar_60th_Clone_Knife { model = "solar_60th_Weapons_Secondary"; Knife = "Clone_Knife"; };
        class solar_60th_VibroKnife { model = "solar_60th_Weapons_Secondary"; Knife = "VibroKnife"; };
    };
};
