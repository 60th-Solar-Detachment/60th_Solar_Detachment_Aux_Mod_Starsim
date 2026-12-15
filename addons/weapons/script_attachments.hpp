// shared attachment lists for our primaries. the suppressor itself is in the attachments addon

// addons the lists use, anything using SLOTS needs these loaded first
#define ATTACHMENT_ADDONS "3AS_Main", "3AS_Weapons_ACC", "3AS_Weapons_Imperial", "rri_armoury_weapons_core"

// optics. Firepuncher, Scattergun, Z-6 don't get any
// SOB Holo-MRCO/MRD/RCO in blue/green/red
#define OPTICS_SOB rri_armoury_weapons_core_HMRCO_Blue = 1; \
    rri_armoury_weapons_core_HMRCO_Green = 1; \
    rri_armoury_weapons_core_HMRCO_Red = 1; \
    rri_armoury_weapons_core_HMRD_Blue = 1; \
    rri_armoury_weapons_core_HMRD_Green = 1; \
    rri_armoury_weapons_core_HMRD_Red = 1; \
    rri_armoury_weapons_core_HRCO_Blue = 1; \
    rri_armoury_weapons_core_HRCO_Green = 1; \
    rri_armoury_weapons_core_HRCO_Red = 1

// SOB (RRI) Holosight, blue, green and red
#define OPTICS_SOB_HOLOSIGHT rri_armoury_weapons_core_Holo_Blue = 1; \
    rri_armoury_weapons_core_Holo_Green = 1; \
    rri_armoury_weapons_core_Holo_Red = 1

// SOB (RRI) Holo-DMS, blue, green and red
#define OPTICS_SOB_HDMS rri_armoury_weapons_core_HDMS_Blue = 1; \
    rri_armoury_weapons_core_HDMS_Green = 1; \
    rri_armoury_weapons_core_HDMS_Red = 1

// muzzles. DC-17S barrel is our suppressor version
#define MUZZLES 3AS_muzzle_DC15LE_F = 1; \
    solar_60th_muzzle_DC17S_Suppressor = 1

// Firepuncher and DC-15L don't get the DC17S muzzle
#define MUZZLES_NO_DC17S 3AS_muzzle_DC15LE_F = 1

// Bipods (UnderBarrelSlot)
#define BIPODS 3AS_bipod_DC15L_F = 1; \
    3AS_bipod_VK38X_F = 1

// suppressed sound per mode. 3AS sets SilencedSound to the normal full volume shot (Scattergun has none) so we
// swap in the muffled one. MODE has to be in the parent's forward declaration too
#define QUIET(MODE) \
    class MODE: MODE { \
        sounds[] = {"StandardSound", "SilencedSound"}; \
        class BaseSoundModeType; \
        class SilencedSound: BaseSoundModeType { \
            soundSetShot[] = {"solar_60th_Blaster_Suppressed_SoundSet"}; \
        }; \
    }

// DC-15S and DC-15C share fire modes
#define DECL_DC15S class WeaponSlotsInfo; class FullAuto; class Single; class single_medium_optics1; class single_far_optics2
#define QUIET_DC15S QUIET(FullAuto); QUIET(Single); QUIET(single_medium_optics1); QUIET(single_far_optics2)

// slots need declaring at the top of the weapon config (class CowsSlot; etc)

// replaces the whole list, so put anything the parent had in MUZZLE_LIST/BIPOD_LIST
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
