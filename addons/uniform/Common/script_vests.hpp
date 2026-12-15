// used by every vest config

// protection levels (anything not listed gets nothing)
//   1: armour 8,  passThrough 0.5. chest
//   2: armour 12, passThrough 0.4. chest
//   3: armour 16, passThrough 0.3. chest, body, arms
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

// Supply150 = 15 lb, Supply300 = 30 lb
#define VEST_INFO_LOAD(LEVEL,SUPPLY) \
    class ItemInfo: ItemInfo { \
        containerClass = SUPPLY; \
        mass = 80; \
        LEVEL; \
    }
#define VEST_INFO(LEVEL) VEST_INFO_LOAD(LEVEL,"Supply150")

// Pauldron and kama materials (Command Pauldron)
#define PAULDRON_MATERIALS \
    hiddenSelectionsMaterials[] = { \
        "\z\solar_60th\addons\uniform\data\thermal\PlatoonVest.rvmat", \
        "\z\solar_60th\addons\uniform\data\thermal\Kama.rvmat" \
    }
