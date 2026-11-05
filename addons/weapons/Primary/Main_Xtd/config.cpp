class CfgPatches {
    class solar_60th_weapons_Primary_Xtd {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {};
    };
};

// ACE Arsenal Extended: collapses every gun in Primary/ into one "Weapons" entry, one category per role
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Weapons_Primary {
            label = "Weapons";
            author = "Caleb";
            options[] = { "Basic", "ARC", "ARF", "TL_SL", "CQC", "Marksman", "FireSupport" };

            class Basic {
                label = "Basic";
                values[] = { "DC_15S", "DC_15A", "DC_15C", "DC_15M_SMG", "DC_15M_GL" };
                changeingame = 0;
                alwaysSelectable = 1;
                class DC_15S { label = "DC-15S"; description = "Clone Carbine"; };
                class DC_15A { label = "DC-15A"; description = "Clone Rifle"; };
                class DC_15C { label = "DC-15C"; description = "Clone Carbine"; };
                class DC_15M_SMG { label = "DC-15M SMG"; description = "Clone SMG"; };
                class DC_15M_GL { label = "DC-15M GL"; description = "Clone SMG + Anti-Material Launcher"; };
            };
            class ARC {
                label = "ARC";
                values[] = { "Westar_M5" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Westar_M5 { label = "Westar-M5"; description = "Blaster Rifle"; };
            };
            class ARF {
                label = "ARF";
                values[] = { "Firepuncher", "NT_242" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Firepuncher { label = "Firepuncher"; description = "Sniper Rifle"; };
                class NT_242 { label = "NT-242"; description = "Anti-Material Sniper Rifle"; };
            };
            class TL_SL {
                label = "TL/SL";
                values[] = { "DC_15S_GL", "DC_15A_GL", "DC_15C_GL", "Westar_M5_GL", "DP_23_GL" };
                changeingame = 0;
                alwaysSelectable = 1;
                class DC_15S_GL { label = "DC-15S GL"; description = "Clone Carbine + Grenade Launcher"; };
                class DC_15A_GL { label = "DC-15A GL"; description = "Clone Rifle + Grenade Launcher"; };
                class DC_15C_GL { label = "DC-15C GL"; description = "Clone Carbine + Grenade Launcher"; };
                class Westar_M5_GL { label = "Westar-M5 GL"; description = "Blaster Rifle + Grenade Launcher"; };
                class DP_23_GL { label = "DP-23 GL"; description = "Scatterblaster + Grenade Launcher"; };
            };
            class CQC {
                label = "CQC";
                values[] = { "DP_23", "Scattergun", "DC_19" };
                changeingame = 0;
                alwaysSelectable = 1;
                class DP_23 { label = "DP-23"; description = "Scatterblaster"; };
                class Scattergun { label = "Scattergun"; description = "Scatter Blaster"; };
                class DC_19 { label = "DC-19"; description = "Stealth Carbine"; };
            };
            class Marksman {
                label = "Marksman";
                values[] = { "Valken_38X", "DC_15X", "DC_15LE", "DC_15M_Sniper" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Valken_38X { label = "Valken 38X"; description = "Sniper Rifle"; };
                class DC_15X { label = "DC-15X"; description = "Heavy Sniper Rifle"; };
                class DC_15LE { label = "DC-15LE"; description = "Marksman Rifle"; };
                class DC_15M_Sniper { label = "DC-15M Sniper"; description = "Marksman Rifle"; };
            };
            class FireSupport {
                label = "Fire Support";
                values[] = { "Z_6", "DC_15L", "T_21" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Z_6 { label = "Z-6"; description = "Rotary Cannon"; };
                class DC_15L { label = "DC-15L"; description = "Clone LMG"; };
                class T_21 { label = "T-21"; description = "Heavy Repeating Blaster"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_DC15S       { model = "solar_60th_Weapons_Primary"; Basic = "DC_15S"; };
        class solar_60th_DC15A       { model = "solar_60th_Weapons_Primary"; Basic = "DC_15A"; };
        class solar_60th_DC15C       { model = "solar_60th_Weapons_Primary"; Basic = "DC_15C"; };
        class solar_60th_DC15M_SMG   { model = "solar_60th_Weapons_Primary"; Basic = "DC_15M_SMG"; };
        class solar_60th_DC15M_GL    { model = "solar_60th_Weapons_Primary"; Basic = "DC_15M_GL"; };
        class solar_60th_WestarM5    { model = "solar_60th_Weapons_Primary"; ARC = "Westar_M5"; };
        class solar_60th_Firepuncher { model = "solar_60th_Weapons_Primary"; ARF = "Firepuncher"; };
        class solar_60th_NT          { model = "solar_60th_Weapons_Primary"; ARF = "NT_242"; };
        class solar_60th_DC15S_GL    { model = "solar_60th_Weapons_Primary"; TL_SL = "DC_15S_GL"; };
        class solar_60th_DC15A_GL    { model = "solar_60th_Weapons_Primary"; TL_SL = "DC_15A_GL"; };
        class solar_60th_DC15C_GL    { model = "solar_60th_Weapons_Primary"; TL_SL = "DC_15C_GL"; };
        class solar_60th_WestarM5_GL { model = "solar_60th_Weapons_Primary"; TL_SL = "Westar_M5_GL"; };
        class solar_60th_DP23_GL     { model = "solar_60th_Weapons_Primary"; TL_SL = "DP_23_GL"; };
        class solar_60th_DP23        { model = "solar_60th_Weapons_Primary"; CQC = "DP_23"; };
        class solar_60th_Scattergun  { model = "solar_60th_Weapons_Primary"; CQC = "Scattergun"; };
        class solar_60th_DC19        { model = "solar_60th_Weapons_Primary"; CQC = "DC_19"; };
        class solar_60th_Valken38X   { model = "solar_60th_Weapons_Primary"; Marksman = "Valken_38X"; };
        class solar_60th_DC15X       { model = "solar_60th_Weapons_Primary"; Marksman = "DC_15X"; };
        class solar_60th_DC15LE      { model = "solar_60th_Weapons_Primary"; Marksman = "DC_15LE"; };
        class solar_60th_DC15M_Sniper { model = "solar_60th_Weapons_Primary"; Marksman = "DC_15M_Sniper"; };
        class solar_60th_Z6          { model = "solar_60th_Weapons_Primary"; FireSupport = "Z_6"; };
        class solar_60th_DC15L       { model = "solar_60th_Weapons_Primary"; FireSupport = "DC_15L"; };
        class solar_60th_T21         { model = "solar_60th_Weapons_Primary"; FireSupport = "T_21"; };
    };
};
