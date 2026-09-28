class CfgPatches {
    class solar_60th_weapons_Tertiary_Xtd {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {};
    };
};

// ACE Arsenal Extended: collapses every launcher in Tertiary/ into one "Launchers" entry
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Weapons_Tertiary {
            label = "Launchers";
            author = "Caleb";
            options[] = { "HH12", "Guided", "RPS" };

            class HH12 {
                label = "HH12";
                values[] = { "HH12" };
                changeingame = 0;
                alwaysSelectable = 1;
                class HH12 { label = "HH12"; description = "Rocket Launcher"; };
            };
            class Guided {
                label = "Guided";
                values[] = { "PLX_1" };
                changeingame = 0;
                alwaysSelectable = 1;
                class PLX_1 { label = "PLX-1"; description = "Guided Missile Launcher Platform"; };
            };
            class RPS {
                label = "RPS";
                values[] = { "RPS6", "RPS6_HP", "RPS6_JLTS" };
                changeingame = 0;
                alwaysSelectable = 1;
                class RPS6 { label = "RPS6 Disposable"; description = "Disposable Rocket Launcher"; };
                class RPS6_HP { label = "RPS6 HP"; description = "Heavy Projectile"; };
                class RPS6_JLTS { label = "RPS-6"; description = "Rocket Launcher"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_HH12      { model = "solar_60th_Weapons_Tertiary"; HH12 = "HH12"; };
        class solar_60th_PLX1      { model = "solar_60th_Weapons_Tertiary"; Guided = "PLX_1"; };
        class solar_60th_RPS6      { model = "solar_60th_Weapons_Tertiary"; RPS = "RPS6"; };
        class solar_60th_RPS6_HP   { model = "solar_60th_Weapons_Tertiary"; RPS = "RPS6_HP"; };
        class solar_60th_RPS6_JLTS { model = "solar_60th_Weapons_Tertiary"; RPS = "RPS6_JLTS"; };
    };
};
