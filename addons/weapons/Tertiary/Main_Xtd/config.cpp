class CfgPatches {
    class solar_60th_weapons_Tertiary_Xtd {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {};
    };
};

// ACE Arsenal Extended: collapses every launcher in Tertiary/ into one "Launchers" entry, one category per qualification
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Weapons_Tertiary {
            label = "Launchers";
            author = "Caleb";
            options[] = { "Basic", "PerPlatoon", "AntiTank" };

            class Basic {
                label = "Basic";
                values[] = { "RPS6" };
                changeingame = 0;
                alwaysSelectable = 1;
                class RPS6 { label = "RPS6 Disposable"; description = "Disposable Rocket Launcher"; };
            };
            class PerPlatoon {
                label = "2 Per Platoon";
                values[] = { "PLX_1" };
                changeingame = 0;
                alwaysSelectable = 1;
                class PLX_1 { label = "PLX-1"; description = "Guided Missile Launcher Platform"; };
            };
            class AntiTank {
                label = "Anti-Tank Qualified";
                values[] = { "HH12", "RPS6_JLTS", "RPS6_HP" };
                changeingame = 0;
                alwaysSelectable = 1;
                class HH12 { label = "HH12"; description = "Rocket Launcher"; };
                class RPS6_JLTS { label = "RPS-6 Reloadable"; description = "Reloadable Rocket Launcher"; };
                class RPS6_HP { label = "RPS6 HP"; description = "Heavy Projectile"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_HH12      { model = "solar_60th_Weapons_Tertiary"; AntiTank = "HH12"; };
        class solar_60th_PLX1      { model = "solar_60th_Weapons_Tertiary"; PerPlatoon = "PLX_1"; };
        class solar_60th_RPS6      { model = "solar_60th_Weapons_Tertiary"; Basic = "RPS6"; };
        class solar_60th_RPS6_HP   { model = "solar_60th_Weapons_Tertiary"; AntiTank = "RPS6_HP"; };
        class solar_60th_RPS6_JLTS { model = "solar_60th_Weapons_Tertiary"; AntiTank = "RPS6_JLTS"; };
    };
};
