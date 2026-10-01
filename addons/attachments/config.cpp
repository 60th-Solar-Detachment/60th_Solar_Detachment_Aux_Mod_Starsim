class CfgPatches {
    class solar_60th_attachments {
        name = "60th Solar Detachment - Attachments";
        author = "Caleb";
        units[] = {};
        weapons[] = {"solar_60th_muzzle_DC17S_Suppressor"};
        requiredVersion = 2.0;
        requiredAddons[] = {
            "3AS_Main",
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

// Muzzles (MuzzleSlot). The DC-17S barrel is our suppressor version of 3AS's (solar_60th_muzzle_DC17S_Suppressor)
#define MUZZLES 3AS_muzzle_DC15LE_F = 1; \
    solar_60th_muzzle_DC17S_Suppressor = 1

// Firepuncher doesn't get the DC17S muzzle
#define MUZZLES_NO_DC17S 3AS_muzzle_DC15LE_F = 1

// Suppressed sound for one fire mode: the suppressor switches every mode to SilencedSound, which 3AS sets to the same
// full volume shot (and the Scattergun doesn't have), so every mode gets the muffled blaster instead.
// MODE must also be declared in the parent's forward declaration below
#define QUIET(MODE) \
    class MODE: MODE { \
        sounds[] = {"StandardSound", "SilencedSound"}; \
        class BaseSoundModeType; \
        class SilencedSound: BaseSoundModeType { \
            soundSetShot[] = {"solar_60th_Blaster_Suppressed_SoundSet"}; \
        }; \
    }

// Every mode each 3AS rifle lists in modes[], AI ranged modes included
#define QUIET_DC15A QUIET(Single); QUIET(single_medium_optics1); QUIET(single_far_optics2)
#define QUIET_DC15S QUIET(FullAuto); QUIET(Single); QUIET(single_medium_optics1); QUIET(single_far_optics2)
#define QUIET_WESTAR QUIET(Single); QUIET(Burst); QUIET(FullAuto)
#define QUIET_DP23 QUIET(Single); QUIET(Single_close); QUIET(Single_far)
#define QUIET_VALKEN QUIET(Single); QUIET(single_close_optics1); QUIET(single_medium_optics1); QUIET(single_far_optics2)
#define QUIET_DC15L QUIET(FullAuto); QUIET(close); QUIET(short); QUIET(medium); QUIET(far_optic1); QUIET(far_optic2)
#define QUIET_DC15X QUIET(Single); QUIET(far_optic1); QUIET(medium_optic2); QUIET(far_optic2)

// Forward declarations of each 3AS rifle's slots and modes
#define DECL_DC15A class WeaponSlotsInfo; class Single; class single_medium_optics1; class single_far_optics2
#define DECL_DC15S class WeaponSlotsInfo; class FullAuto; class Single; class single_medium_optics1; class single_far_optics2
#define DECL_WESTAR class WeaponSlotsInfo; class Single; class Burst; class FullAuto
#define DECL_DP23 class WeaponSlotsInfo; class Single; class Single_close; class Single_far
#define DECL_VALKEN class WeaponSlotsInfo; class Single; class single_close_optics1; class single_medium_optics1; class single_far_optics2
#define DECL_DC15L class WeaponSlotsInfo; class FullAuto; class close; class short; class medium; class far_optic1; class far_optic2
#define DECL_DC15X class WeaponSlotsInfo; class Single; class far_optic1; class medium_optic2; class far_optic2

class CfgSoundShaders {
    // Muffled blaster: 3AS's DC-15S shot, quiet and short range
    class solar_60th_Blaster_Suppressed_SoundShader {
        samples[] = {
            {"3AS\3AS_Main\Sounds\DC15S\DC15s_Shot_1.ogg", 1},
            {"3AS\3AS_Main\Sounds\DC15S\DC15S_Shot_2.ogg", 1},
            {"3AS\3AS_Main\Sounds\DC15S\DC15S_Shot_3.ogg", 1},
            {"3AS\3AS_Main\Sounds\DC15S\DC15S_Shot_4.ogg", 1}
        };
        volume = 0.35;
        range = 150;
    };
};

class CfgSoundSets {
    class solar_60th_Blaster_Suppressed_SoundSet {
        soundShaders[] = {"solar_60th_Blaster_Suppressed_SoundShader"};
        volumeFactor = 1;
        volumeCurve = "InverseSquare2Curve";
        sound3DProcessingType = "WeaponMediumShot3DProcessingType";
        distanceFilter = "weaponShotDistanceFreqAttenuationFilter";
        occlusionFactor = 0.5;
        obstructionFactor = 0.3;
        spatial = 1;
        doppler = 0;
        loop = 0;
    };
};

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
    class ItemCore;

    // 3AS
    class 3AS_muzzle_DC17S_F: ItemCore { class ItemInfo; };
    class 3AS_DC15A_Base_F;
    class 3AS_DC15A_F: 3AS_DC15A_Base_F { DECL_DC15A; };
    class 3AS_DC15A_GL: 3AS_DC15A_Base_F { DECL_DC15A; };
    class 3AS_DC15S_Base_F;
    class 3AS_DC15S_F: 3AS_DC15S_Base_F { DECL_DC15S; };
    class 3AS_DC15S_GL: 3AS_DC15S_Base_F { DECL_DC15S; };
    class 3AS_DC15C_Base_F;
    class 3AS_DC15C_F: 3AS_DC15C_Base_F { DECL_DC15S; };
    class 3AS_DC15C_GL: 3AS_DC15C_Base_F { DECL_DC15S; };
    class 3AS_WestarM5_Base_F;
    class 3AS_WestarM5_F: 3AS_WestarM5_Base_F { DECL_WESTAR; };
    class 3AS_WestarM5_GL: 3AS_WestarM5_Base_F { DECL_WESTAR; };
    class 3AS_DP23_Base_F;
    class 3AS_DP23_F: 3AS_DP23_Base_F { DECL_DP23; };
    class 3AS_DP23_GL: 3AS_DP23_Base_F { DECL_DP23; };
    class 3AS_ScatterGun_Base_F;
    class 3AS_ScatterGun_F: 3AS_ScatterGun_Base_F { class WeaponSlotsInfo; class Single; };
    class 3AS_Valken38X_Base_F;
    class 3AS_Valken38X_F: 3AS_Valken38X_Base_F { DECL_VALKEN; };
    class 3AS_DC15L_Base_F;
    class 3AS_DC15L_F: 3AS_DC15L_Base_F { DECL_DC15L; };
    class 3AS_DC15X_Base_F;
    class 3AS_DC15X_F: 3AS_DC15X_Base_F { DECL_DC15X; };

    // 3AS's DC-17S barrel as a suppressor: same handling (+25% damage and velocity, tighter spread), but the
    // weapon plays its suppressed sound (the muffled blaster above) and AI barely hear or see the shot
    class solar_60th_muzzle_DC17S_Suppressor: 3AS_muzzle_DC17S_F {
        author = "Caleb";
        displayName = "[60th] DC-17S Suppressor";
        descriptionShort = "Suppressed DC-17S barrel for 60th primaries. Muffles the shot and hides it from AI.";
        class ItemInfo: ItemInfo {
            soundTypeIndex = 1;
            class AmmoCoef {
                hit = 1.25;
                typicalSpeed = 1;
                airFriction = 1;
                visibleFire = 0.3;
                audibleFire = 0.04;
                visibleFireTime = 0.5;
                audibleFireTime = 0.5;
                cost = 1;
            };
        };
    };
    // Legion Studios
    class ls_weapon_firepuncher_base;
    class ls_weapon_firepuncher: ls_weapon_firepuncher_base { class WeaponSlotsInfo; };
    // Indecisive Armoury
    class IDA_Z6: arifle_MX_Base_F { class WeaponSlotsInfo; };

    // Base
    class solar_60th_DC15A: 3AS_DC15A_F {
        SLOTS(OPTICS_DC15LE,MUZZLES,BIPODS);
        QUIET_DC15A;
    };
    class solar_60th_DC15S: 3AS_DC15S_F {
        SLOTS(OPTICS_DC15S,MUZZLES,BIPODS);
        QUIET_DC15S;
    };
    class solar_60th_DC15C: 3AS_DC15C_F {
        SLOTS(OPTICS,MUZZLES,BIPODS);
        QUIET_DC15S;
    };
    class solar_60th_DP23: 3AS_DP23_F {
        SLOTS(OPTICS,MUZZLES,BIPODS);
        QUIET_DP23;
    };
    class solar_60th_WestarM5: 3AS_WestarM5_F {
        SLOTS(OPTICS,MUZZLES,BIPODS);
        QUIET_WESTAR;
    };

    // Grenadier
    class solar_60th_DC15A_GL: 3AS_DC15A_GL {
        SLOTS(OPTICS_DC15LE,MUZZLES,BIPODS);
        QUIET_DC15A;
    };
    class solar_60th_DC15S_GL: 3AS_DC15S_GL {
        SLOTS(OPTICS_DC15S,MUZZLES,BIPODS);
        QUIET_DC15S;
    };
    class solar_60th_DC15C_GL: 3AS_DC15C_GL {
        SLOTS(OPTICS,MUZZLES,BIPODS);
        QUIET_DC15S;
    };
    class solar_60th_WestarM5_GL: 3AS_WestarM5_GL {
        SLOTS(OPTICS,MUZZLES,BIPODS);
        QUIET_WESTAR;
    };
    class solar_60th_DP23_GL: 3AS_DP23_GL {
        SLOTS(OPTICS,MUZZLES,BIPODS);
        QUIET_DP23;
    };

    // Shotgun
    class solar_60th_Scattergun: 3AS_ScatterGun_F {
        SLOTS_NO_OPTICS(MUZZLES,BIPODS);
        QUIET(Single);
    };

    // Sniper
    class solar_60th_Valken38X: 3AS_Valken38X_F {
        SLOTS(OPTICS,MUZZLES,BIPODS);
        QUIET_VALKEN;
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
        QUIET_DC15L;
    };
    class solar_60th_DC15X: 3AS_DC15X_F {
        SLOTS(OPTICS,MUZZLES,BIPODS_DC15X);
        QUIET_DC15X;
    };
};
