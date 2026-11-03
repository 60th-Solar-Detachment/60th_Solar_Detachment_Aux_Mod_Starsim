// Attachments shared by the 60th primaries. Each weapon's own config (Primary\<weapon>) lists what it takes with these
// and quiets its fire modes for the DC-17S suppressor. The suppressor itself and its sound are in the attachments addon

// Addons whose scopes, muzzles and bipods the lists below name. Every weapon that uses SLOTS requires them so they
// load first
#define ATTACHMENT_ADDONS "3AS_Main", "3AS_Weapons_ACC", "3AS_Weapons_Imperial", "rri_armoury_weapons_core"

// Optics (CowsSlot). The Firepuncher, Scattergun and Z-6 take none
// SOB (RRI) Holo-MRCO, Holo-MRD and Holo-RCO, each in blue, green and red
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

// Muzzles (MuzzleSlot). The DC-17S barrel is our suppressor version of 3AS's (solar_60th_muzzle_DC17S_Suppressor)
#define MUZZLES 3AS_muzzle_DC15LE_F = 1; \
    solar_60th_muzzle_DC17S_Suppressor = 1

// Firepuncher and DC-15L don't get the DC17S muzzle
#define MUZZLES_NO_DC17S 3AS_muzzle_DC15LE_F = 1

// Bipods (UnderBarrelSlot)
#define BIPODS 3AS_bipod_DC15L_F = 1; \
    3AS_bipod_VK38X_F = 1

// Suppressed sound for one fire mode: the suppressor switches every mode to SilencedSound, which 3AS sets to the same
// full volume shot (and the Scattergun doesn't have), so every mode gets the muffled blaster instead.
// MODE must also be declared in the parent's forward declaration
#define QUIET(MODE) \
    class MODE: MODE { \
        sounds[] = {"StandardSound", "SilencedSound"}; \
        class BaseSoundModeType; \
        class SilencedSound: BaseSoundModeType { \
            soundSetShot[] = {"solar_60th_Blaster_Suppressed_SoundSet"}; \
        }; \
    }

// The DC-15S and DC-15C share their fire modes: forward declaration of the parent's slots and modes, and every mode quieted
#define DECL_DC15S class WeaponSlotsInfo; class FullAuto; class Single; class single_medium_optics1; class single_far_optics2
#define QUIET_DC15S QUIET(FullAuto); QUIET(Single); QUIET(single_medium_optics1); QUIET(single_far_optics2)

// The slot macros below need the slots they touch declared at the top of the weapon's config (class CowsSlot; and so on)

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
