// Shared by the role soldiers (ARC, ARF, Airborne)

// An entry repeated in an array
#define X5(A) A, A, A, A, A
#define X10(A) X5(A), X5(A)
#define X15(A) X10(A), X5(A)

// The same lists for spawning and respawning. The first magazine of each weapon's type is loaded into it; the rest are
// spread over uniform and vest
#define LOADOUT(WEAPONS,MAGAZINES,ITEMS,LINKED) \
    weapons[] = {WEAPONS}; \
    respawnWeapons[] = {WEAPONS}; \
    magazines[] = {MAGAZINES}; \
    respawnMagazines[] = {MAGAZINES}; \
    items[] = {ITEMS}; \
    respawnItems[] = {ITEMS}; \
    linkedItems[] = {LINKED}; \
    respawnLinkedItems[] = {LINKED}

// Every role: a primary, then these
#define ROLE_WEAPONS(PRIMARY) PRIMARY, "solar_60th_DC17S", "solar_60th_Electrobinoculars", "Throw", "Put"

// Every role: the DC-17S flare (loads into its flare muzzle), the primary's first magazine, the DC-17S cell and
// rangefinder batteries. Each role adds its spares after it, in a define of its own (a list can't be a macro argument)
#define ROLE_MAGAZINES(PRIMARY_MAG) "solar_60th_3Rnd_DC17S_Flare_Purple", PRIMARY_MAG, "3AS_16Rnd_EC20_Mag", "Laserbatteries"

#define ROLE_ITEMS "ACE_EntrenchingTool", X5("solar_60th_WristRocket_Ammo"), "ACE_Flashlight_XL50", X5("ACE_CableTie")

#define ROLE_LINKED(VEST,HELMET,NVG) VEST, HELMET, "ItemMap", "B_UavTerminal", "solar_60th_Radio_CWP8", "ItemCompass", "ACE_Altimeter", NVG

// What every role's backpack spawns with: wrist rockets, bandages, splints, tourniquets, a cTab Android and a painkiller
#define TRANSPORT_ITEM(NAME,COUNT) class _xx_##NAME { name = #NAME; count = COUNT; }
#define TRANSPORT_MAGAZINE(NAME,COUNT) class _xx_##NAME { magazine = #NAME; count = COUNT; }
#define ROLE_BACKPACK_CONTENTS \
    class TransportItems { \
        TRANSPORT_ITEM(solar_60th_WristRocket_Ammo,10); \
        TRANSPORT_ITEM(ACE_elasticBandage,20); \
        TRANSPORT_ITEM(ACE_packingBandage,15); \
        TRANSPORT_ITEM(ACE_splint,8); \
        TRANSPORT_ITEM(ACE_tourniquet,8); \
        TRANSPORT_ITEM(ItemAndroid,1); \
    }; \
    class TransportMagazines { \
        TRANSPORT_MAGAZINE(kat_Painkiller,1); \
    }

// One look every time: ls_head_clone only holds LS's clone face, and NoGlasses keeps Arma from handing out random
// facewear
#define ROLE_IDENTITY \
    author = "Caleb"; \
    scope = 2; \
    scopeCurator = 2; \
    side = 1; \
    identityTypes[] = {"LanguageENG_F", "ls_head_clone", "NoGlasses"}; \
    faction = "solar_60th_faction"
