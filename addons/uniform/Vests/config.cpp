class CfgPatches {
    class solar_60th_uniform_Vests {
        units[] = {};
        weapons[] = {
            "solar_60th_Vest_ARC",
            "solar_60th_Vest_ARF",
            "solar_60th_Vest_Modular",
            "solar_60th_Vest_Tanker",
            "solar_60th_Vest_SquadLead",
            "solar_60th_Vest_Airborne1",
            "solar_60th_Vest_Airborne2",
            "solar_60th_Vest_Airborne3",
            "solar_60th_Vest_Command",
            "solar_60th_Vest_PlatoonLead",
            "solar_60th_Vest_Kama"
        };
        requiredVersion = 2.0;
        requiredAddons[] = {"wps_vests"};
    };
};

// Vest protection levels. A hitpoint not listed gets no protection from the vest
//   Level 1 - Airborne: armour 8,  passThrough 0.5. Chest
//   Level 2 - ARF:      armour 12, passThrough 0.4. Chest
//   Level 3 - ARC:      armour 16, passThrough 0.3. Chest, body and arms
#define HITPOINT(CLASS,NAME,ARMOUR,PASS) \
    class CLASS { \
        hitpointName = NAME; \
        armor = ARMOUR; \
        passThrough = PASS; \
    }

// Chest covers the chest, diaphragm and abdomen hitpoints
#define CHEST(ARMOUR,PASS) \
    HITPOINT(Chest,"HitChest",ARMOUR,PASS); \
    HITPOINT(Diaphragm,"HitDiaphragm",ARMOUR,PASS); \
    HITPOINT(Abdomen,"HitAbdomen",ARMOUR,PASS)

#define LEVEL_1 class HitpointsProtectionInfo { CHEST(8,0.5); }
#define LEVEL_2 class HitpointsProtectionInfo { CHEST(12,0.4); }
#define LEVEL_3 class HitpointsProtectionInfo { \
        CHEST(16,0.3); \
        HITPOINT(Body,"HitBody",16,0.3); \
        HITPOINT(Arms,"HitArms",16,0.3); \
    }

// Container, weight and protection level for a vest. Supply150 = 15 lb, Supply300 = 30 lb
#define VEST_INFO_LOAD(LEVEL,SUPPLY) \
    class ItemInfo: ItemInfo { \
        containerClass = SUPPLY; \
        mass = 80; \
        LEVEL; \
    }
#define VEST_INFO(LEVEL) VEST_INFO_LOAD(LEVEL,"Supply150")

class CfgWeapons {
    // Wolfpack Studios
    class wps_vests_vest_Base;
    class wps_vests_vest_Arc: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_Arf: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_modular: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_Tanker: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_Sl: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_AirB1: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_AirB2: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_AirB3: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_Cmd2: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_Pl2: wps_vests_vest_Base {
        class ItemInfo;
    };
    class wps_vests_vest_Kama2: wps_vests_vest_Base {
        class ItemInfo;
    };

    // Level 3 - ARC. Wearing it gives the wrist rocket (equipment\WristRockets)
    class solar_60th_Vest_ARC: wps_vests_vest_Arc {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] ARC Vest";
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\ARCVestTop.rvmat", // Top
            "\z\solar_60th\addons\uniform\data\thermal\ARCVestBottom.rvmat" // Bottom
        };
        VEST_INFO(LEVEL_3);
    };
    // Level 2 - ARF
    class solar_60th_Vest_ARF: wps_vests_vest_Arf {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] ARF Vest";
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\data\thermal\ARFVest.rvmat"};
        VEST_INFO(LEVEL_2);
    };
    // Level 2 - Modular (ARF), 30 lb
    class solar_60th_Vest_Modular: wps_vests_vest_modular {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Modular Vest";
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\data\thermal\MWVest.rvmat"};
        VEST_INFO_LOAD(LEVEL_2,"Supply300");
    };
    // Level 2 - Kama (ARF), 30 lb
    class solar_60th_Vest_Kama: wps_vests_vest_Kama2 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Kama";
        // WPS's material without its thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\data\thermal\Kama.rvmat"};
        VEST_INFO_LOAD(LEVEL_2,"Supply300");
    };
    // Level 1 - Tank Crew
    class solar_60th_Vest_Tanker: wps_vests_vest_Tanker {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Tank Crew Vest";
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\data\thermal\TankCrewVest.rvmat"};
        VEST_INFO(LEVEL_1);
    };
    // Level 1 - Squad Lead (Airborne)
    class solar_60th_Vest_SquadLead: wps_vests_vest_Sl {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Squad Lead Vest";
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\TeamLeadVest.rvmat", // Vest
            "\z\solar_60th\addons\uniform\data\thermal\Kama.rvmat" // Kama
        };
        VEST_INFO(LEVEL_1);
    };
    // Level 1 - Airborne
    class solar_60th_Vest_Airborne1: wps_vests_vest_AirB1 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Airborne Vest 1";
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\data\thermal\AirborneVest.rvmat"};
        VEST_INFO(LEVEL_1);
    };
    class solar_60th_Vest_Airborne2: wps_vests_vest_AirB2 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Airborne Vest 2";
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\data\thermal\AirborneVest.rvmat"};
        VEST_INFO(LEVEL_1);
    };
    class solar_60th_Vest_Airborne3: wps_vests_vest_AirB3 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Airborne Vest 3";
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {"\z\solar_60th\addons\uniform\data\thermal\AirborneVest3.rvmat"};
        VEST_INFO(LEVEL_1);
    };
    // Level 2 - Command: Command Pauldron and Platoon Lead Pauldron
    class solar_60th_Vest_Command: wps_vests_vest_Cmd2 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Command Pauldron";
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\PlatoonVest.rvmat", // Pauldron
            "\z\solar_60th\addons\uniform\data\thermal\Kama.rvmat" // Kama
        };
        VEST_INFO(LEVEL_2);
    };
    class solar_60th_Vest_PlatoonLead: wps_vests_vest_Pl2 {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Platoon Lead Pauldron";
        // WPS's materials without their thermal stage, so it shows on thermal (uniform\data\thermal)
        hiddenSelectionsMaterials[] = {
            "\z\solar_60th\addons\uniform\data\thermal\PlatoonVest.rvmat", // Pauldron
            "\z\solar_60th\addons\uniform\data\thermal\Kama.rvmat" // Kama
        };
        VEST_INFO(LEVEL_2);
    };
};


// ACE Arsenal Extended: every vest in one "Vests" entry, one category per role
class XtdGearModels {
    class CfgWeapons {
        class solar_60th_Vests {
            label = "Vests";
            author = "Caleb";
            options[] = { "ARF", "ARC", "Airborne", "Command", "Misc" };

            class ARF {
                label = "ARF";
                values[] = { "Modular", "Pouches", "Kama" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Modular { label = "Modular"; description = "Modular Vest, level 2, 30 lb"; };
                class Pouches { label = "Pouches"; description = "ARF Vest, level 2"; };
                class Kama    { label = "Kama";    description = "Kama, level 2, 30 lb"; };
            };
            class ARC {
                label = "ARC";
                values[] = { "Plating", "Atticus", "Violet" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Plating { label = "Plating"; description = "ARC Vest, level 3 (chest, body and arms). Has the wrist rocket"; };
                class Atticus { label = "Atticus"; description = "Atticus's ARC Vest, level 3. Has the wrist rocket"; };
                class Violet { label = "Violet"; description = "Violet's ARC Vest, level 3. Has the wrist rocket"; };
            };
            class Airborne {
                label = "Airborne";
                values[] = { "SquadLead", "Vest1", "Vest2", "Vest3" };
                changeingame = 0;
                alwaysSelectable = 1;
                class SquadLead { label = "Squad Lead"; description = "Squad Lead Vest, level 1"; };
                class Vest1     { label = "Vest 1";     description = "Airborne Vest 1, level 1"; };
                class Vest2     { label = "Vest 2";     description = "Airborne Vest 2, level 1"; };
                class Vest3     { label = "Vest 3";     description = "Airborne Vest 3, level 1"; };
            };
            class Command {
                label = "Command";
                values[] = { "Command", "PlatoonLead" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Command     { label = "Command";     description = "Command Pauldron with Kama, level 2"; };
                class PlatoonLead { label = "Platoon Lead"; description = "Platoon Lead Pauldron with Kama, level 2"; };
            };
            class Misc {
                label = "Misc";
                values[] = { "Tanker" };
                changeingame = 0;
                alwaysSelectable = 1;
                class Tanker { label = "Tank Crew"; description = "Tank Crew Vest, level 1"; };
            };
        };
    };
};

class XtdGearInfos {
    class CfgWeapons {
        class solar_60th_Vest_Modular   { model = "solar_60th_Vests"; ARF = "Modular"; };
        class solar_60th_Vest_ARF       { model = "solar_60th_Vests"; ARF = "Pouches"; };
        class solar_60th_Vest_Kama      { model = "solar_60th_Vests"; ARF = "Kama"; };
        class solar_60th_Vest_ARC       { model = "solar_60th_Vests"; ARC = "Plating"; };
        class solar_60th_Vest_SquadLead { model = "solar_60th_Vests"; Airborne = "SquadLead"; };
        class solar_60th_Vest_Airborne1 { model = "solar_60th_Vests"; Airborne = "Vest1"; };
        class solar_60th_Vest_Airborne2 { model = "solar_60th_Vests"; Airborne = "Vest2"; };
        class solar_60th_Vest_Airborne3 { model = "solar_60th_Vests"; Airborne = "Vest3"; };
        class solar_60th_Vest_Tanker    { model = "solar_60th_Vests"; Misc = "Tanker"; };
        class solar_60th_Vest_Command     { model = "solar_60th_Vests"; Command = "Command"; };
        class solar_60th_Vest_PlatoonLead { model = "solar_60th_Vests"; Command = "PlatoonLead"; };
    };
};
