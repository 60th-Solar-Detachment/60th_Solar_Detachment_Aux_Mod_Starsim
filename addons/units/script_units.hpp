// Shared by the role soldiers (ARC, ARF, Airborne)

// An entry repeated in an array
#define X5(A) A, A, A, A, A
#define X10(A) X5(A), X5(A)
#define X15(A) X10(A), X5(A)

// same for spawn and respawn. first mag of each type gets loaded, rest go in uniform/vest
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

// every role: DC-17S flare, primary mag, DC-17S cell, rangefinder batteries. spares go in each role's own define
// (can't pass a list as a macro arg)
#define ROLE_MAGAZINES(PRIMARY_MAG) "solar_60th_3Rnd_DC17S_Flare_Purple", PRIMARY_MAG, "3AS_16Rnd_EC20_Mag", "Laserbatteries"

#define ROLE_ITEMS "ACE_EntrenchingTool", X5("solar_60th_WristRocket_Ammo"), "ACE_Flashlight_XL50", X5("ACE_CableTie")

#define ROLE_LINKED(VEST,HELMET,NVG) VEST, HELMET, "ItemMap", "B_UavTerminal", "solar_60th_Radio_CWP8", "ItemCompass", "ACE_Altimeter", NVG

// backpack: wrist rockets, bandages, splints, TQs, cTab android, painkiller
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

// ls_head_clone is just the clone face, NoGlasses stops random facewear
#define ROLE_IDENTITY \
    author = "Caleb"; \
    scope = 2; \
    scopeCurator = 2; \
    side = 1; \
    identityTypes[] = {"LanguageENG_F", "ls_head_clone", "NoGlasses"}; \
    faction = "solar_60th_faction"
