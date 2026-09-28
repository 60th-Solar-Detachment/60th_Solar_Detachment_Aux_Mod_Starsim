class CfgPatches {
    class solar_60th_attachments {
        name = "60th Solar Detachment - Attachments";
        author = "Caleb";
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.0;
        requiredAddons[] = {
            "solar_60th_weapons_DC_15A",
            "solar_60th_weapons_DC_15S",
            "solar_60th_weapons_DC_15C",
            "solar_60th_weapons_Westar",
            "solar_60th_weapons_DP_23",
            "solar_60th_weapons_Scattergun",
            "solar_60th_weapons_Valken",
            "solar_60th_weapons_Firepuncher",
            "solar_60th_weapons_Z6",
            "solar_60th_weapons_DC_15L",
            "solar_60th_weapons_DC_15X",
            "3AS_Weapons_ACC",
            "3AS_Weapons_Imperial"
        };
    };
};

// Optics (CowsSlot), shared by everything except the Firepuncher, Scattergun and Z-6
#define OPTICS_COMMON 3AS_optic_DC15X_F = 1; \
    3AS_Imp_Optic_2 = 1; \
    3AS_Imp_Optic_DLT19x = 1; \
    3AS_Imp_Optic_3 = 1; \
    3AS_Imp_Optic_4 = 1; \
    3AS_Imp_Optic_1 = 1; \
    3AS_optic_VK38X_F = 1; \
    3AS_Optic_Scope_WestarM5 = 1

// Standard list, no DC-15LE scope
#define OPTICS OPTICS_COMMON; \
    3AS_optic_DC15C_F = 1; \
    3AS_optic_DC15L_F = 1

// DC-15A and DC-15L only: standard list plus the DC-15LE scope
#define OPTICS_DC15LE OPTICS; 3AS_optic_DC15LE_F = 1

// DC-15S: no DC-15C or DC-15L scopes
#define OPTICS_DC15S OPTICS_COMMON

// Muzzles (MuzzleSlot)
#define MUZZLES 3AS_muzzle_DC15LE_F = 1; \
    3AS_muzzle_DC17S_F = 1

// Firepuncher doesn't get the DC17S muzzle
#define MUZZLES_NO_DC17S 3AS_muzzle_DC15LE_F = 1

// Bipods (UnderBarrelSlot)
#define BIPODS 3AS_bipod_DC15L_F = 1; \
    3AS_bipod_VK38X_F = 1

// Bipods each parent weapon already accepted, kept alongside the new ones
#define BIPODS_DC15X BIPODS; 3AS_bipod_DC15X_F = 1
#define BIPODS_FIREPUNCHER BIPODS; bipod_01_F_blk = 1

// Replaces each slot's list, so anything the parent already accepted must be in MUZZLE_LIST/BIPOD_LIST
#define SLOTS(OPTIC_LIST,MUZZLE_LIST,BIPOD_LIST) \
    class WeaponSlotsInfo: WeaponSlotsInfo { \
        class CowsSlot: CowsSlot { \
            class compatibleItems { \
                OPTIC_LIST; \
            }; \
        }; \
        class MuzzleSlot: MuzzleSlot { \
            class compatibleItems { \
                MUZZLE_LIST; \
            }; \
        }; \
        class UnderBarrelSlot: UnderBarrelSlot { \
            class compatibleItems { \
                BIPOD_LIST; \
            }; \
        }; \
    }

// Same as SLOTS but with no scopes (Firepuncher, Scattergun)
#define SLOTS_NO_OPTICS(MUZZLE_LIST,BIPOD_LIST) \
    class WeaponSlotsInfo: WeaponSlotsInfo { \
        class CowsSlot: CowsSlot { \
            class compatibleItems {}; \
        }; \
        class MuzzleSlot: MuzzleSlot { \
            class compatibleItems { \
                MUZZLE_LIST; \
            }; \
        }; \
        class UnderBarrelSlot: UnderBarrelSlot { \
            class compatibleItems { \
                BIPOD_LIST; \
            }; \
        }; \
    }

// Empties every attachment slot (Z-6)
#define NO_SLOTS \
    class WeaponSlotsInfo: WeaponSlotsInfo { \
        class CowsSlot: CowsSlot { \
            class compatibleItems {}; \
        }; \
        class MuzzleSlot: MuzzleSlot { \
            class compatibleItems {}; \
        }; \
        class PointerSlot: PointerSlot { \
            class compatibleItems {}; \
        }; \
        class UnderBarrelSlot: UnderBarrelSlot { \
            class compatibleItems {}; \
        }; \
    }

class CowsSlot;
class MuzzleSlot;
class PointerSlot;
class UnderBarrelSlot;

class CfgWeapons {
    class arifle_MX_Base_F;

    // 3AS
    class 3AS_DC15A_Base_F;
    class 3AS_DC15A_F: 3AS_DC15A_Base_F { class WeaponSlotsInfo; };
    class 3AS_DC15A_GL: 3AS_DC15A_Base_F { class WeaponSlotsInfo; };
    class 3AS_DC15S_Base_F;
    class 3AS_DC15S_F: 3AS_DC15S_Base_F { class WeaponSlotsInfo; };
    class 3AS_DC15S_GL: 3AS_DC15S_Base_F { class WeaponSlotsInfo; };
    class 3AS_DC15C_Base_F;
    class 3AS_DC15C_F: 3AS_DC15C_Base_F { class WeaponSlotsInfo; };
    class 3AS_DC15C_GL: 3AS_DC15C_Base_F { class WeaponSlotsInfo; };
    class 3AS_WestarM5_Base_F;
    class 3AS_WestarM5_F: 3AS_WestarM5_Base_F { class WeaponSlotsInfo; };
    class 3AS_WestarM5_GL: 3AS_WestarM5_Base_F { class WeaponSlotsInfo; };
    class 3AS_DP23_Base_F;
    class 3AS_DP23_F: 3AS_DP23_Base_F { class WeaponSlotsInfo; };
    class 3AS_DP23_GL: 3AS_DP23_Base_F { class WeaponSlotsInfo; };
    class 3AS_ScatterGun_Base_F;
    class 3AS_ScatterGun_F: 3AS_ScatterGun_Base_F { class WeaponSlotsInfo; };
    class 3AS_Valken38X_Base_F;
    class 3AS_Valken38X_F: 3AS_Valken38X_Base_F { class WeaponSlotsInfo; };
    class 3AS_DC15L_Base_F;
    class 3AS_DC15L_F: 3AS_DC15L_Base_F { class WeaponSlotsInfo; };
    class 3AS_DC15X_Base_F;
    class 3AS_DC15X_F: 3AS_DC15X_Base_F { class WeaponSlotsInfo; };
    // Legion Studios
    class ls_weapon_firepuncher_base;
    class ls_weapon_firepuncher: ls_weapon_firepuncher_base { class WeaponSlotsInfo; };
    // Indecisive Armoury
    class IDA_Z6: arifle_MX_Base_F { class WeaponSlotsInfo; };

    // Base
    class solar_60th_DC15A: 3AS_DC15A_F {
        SLOTS(OPTICS_DC15LE,MUZZLES,BIPODS);
    };
    class solar_60th_DC15S: 3AS_DC15S_F {
        SLOTS(OPTICS_DC15S,MUZZLES,BIPODS);
    };
    class solar_60th_DC15C: 3AS_DC15C_F {
        SLOTS(OPTICS,MUZZLES,BIPODS);
    };
    class solar_60th_DP23: 3AS_DP23_F {
        SLOTS(OPTICS,MUZZLES,BIPODS);
    };
    class solar_60th_WestarM5: 3AS_WestarM5_F {
        SLOTS(OPTICS,MUZZLES,BIPODS);
    };

    // Grenadier
    class solar_60th_DC15A_GL: 3AS_DC15A_GL {
        SLOTS(OPTICS_DC15LE,MUZZLES,BIPODS);
    };
    class solar_60th_DC15S_GL: 3AS_DC15S_GL {
        SLOTS(OPTICS_DC15S,MUZZLES,BIPODS);
    };
    class solar_60th_DC15C_GL: 3AS_DC15C_GL {
        SLOTS(OPTICS,MUZZLES,BIPODS);
    };
    class solar_60th_WestarM5_GL: 3AS_WestarM5_GL {
        SLOTS(OPTICS,MUZZLES,BIPODS);
    };
    class solar_60th_DP23_GL: 3AS_DP23_GL {
        SLOTS(OPTICS,MUZZLES,BIPODS);
    };

    // Shotgun
    class solar_60th_Scattergun: 3AS_ScatterGun_F {
        SLOTS_NO_OPTICS(MUZZLES,BIPODS);
    };

    // Sniper
    class solar_60th_Valken38X: 3AS_Valken38X_F {
        SLOTS(OPTICS,MUZZLES,BIPODS);
    };
    class solar_60th_Firepuncher: ls_weapon_firepuncher {
        SLOTS_NO_OPTICS(MUZZLES_NO_DC17S,BIPODS_FIREPUNCHER);
    };

    // Heavy
    class solar_60th_Z6: IDA_Z6 {
        NO_SLOTS;
    };
    class solar_60th_DC15L: 3AS_DC15L_F {
        SLOTS(OPTICS_DC15LE,MUZZLES,BIPODS);
    };
    class solar_60th_DC15X: 3AS_DC15X_F {
        SLOTS(OPTICS,MUZZLES,BIPODS_DC15X);
    };
};
