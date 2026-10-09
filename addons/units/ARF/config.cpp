class CfgPatches {
    class solar_60th_units_ARF {
        units[] = {"solar_60th_Soldier_ARF"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_units", "solar_60th_uniform_Uniforms_Reservist", "solar_60th_uniform_Backpacks", "solar_60th_uniform_Headgear_ARF", "solar_60th_uniform_Vests", "solar_60th_uniform_NVGs", "solar_60th_uniform_Facewear_ARF"};
    };
};

class CfgVehicles {
    // 60th
    class solar_60th_Unit_P2_Base;
    class solar_60th_Backpack_MiniLR;

    // Pre-filled backpack for this role (scope 1, only used by the soldier below)
    class solar_60th_Backpack_MiniLR_ARFLoadout: solar_60th_Backpack_MiniLR {
        scope = 1;
        class TransportItems {
            class _xx_solar_60th_WristRocket_Ammo {
                name = "solar_60th_WristRocket_Ammo";
                count = 10;
            };
            class _xx_ACE_elasticBandage {
                name = "ACE_elasticBandage";
                count = 20;
            };
            class _xx_ACE_packingBandage {
                name = "ACE_packingBandage";
                count = 15;
            };
            class _xx_ACE_splint {
                name = "ACE_splint";
                count = 8;
            };
            class _xx_ACE_tourniquet {
                name = "ACE_tourniquet";
                count = 8;
            };
            class _xx_ItemAndroid {
                name = "ItemAndroid";
                count = 1;
            };
        };
        class TransportMagazines {
            class _xx_kat_Painkiller {
                magazine = "kat_Painkiller";
                count = 1;
            };
        };
    };

    class solar_60th_Soldier_ARF: solar_60th_Unit_P2_Base {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        // One look every time: ls_head_clone only holds LS's clone face, and NoGlasses leaves the facewear slot for
        // ours (InitPost below)
        identityTypes[] = {"LanguageENG_F", "ls_head_clone", "NoGlasses"};
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_ARF";
        displayName = "ARF Trooper";
        backpack = "solar_60th_Backpack_MiniLR_ARFLoadout";
        weapons[] = {
            "solar_60th_Firepuncher",
            "solar_60th_DC17S",
            "solar_60th_Electrobinoculars",
            "Throw",
            "Put"
        };
        respawnWeapons[] = {
            "solar_60th_Firepuncher",
            "solar_60th_DC17S",
            "solar_60th_Electrobinoculars",
            "Throw",
            "Put"
        };
        // the first magazine of each weapon's type is loaded into it; the rest are spread over uniform and vest
        magazines[] = {
            "solar_60th_3Rnd_DC17S_Flare_Purple", // loads into the DC-17S flare muzzle
            "ls_magazine_firepuncher",
            "3AS_16Rnd_EC20_Mag",
            "Laserbatteries",
            "3AS_16Rnd_EC20_Mag",
            "3AS_16Rnd_EC20_Mag",
            "3AS_16Rnd_EC20_Mag",
            "3AS_16Rnd_EC20_Mag",
            "3AS_16Rnd_EC20_Mag",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher"
        };
        respawnMagazines[] = {
            "solar_60th_3Rnd_DC17S_Flare_Purple", // loads into the DC-17S flare muzzle
            "ls_magazine_firepuncher",
            "3AS_16Rnd_EC20_Mag",
            "Laserbatteries",
            "3AS_16Rnd_EC20_Mag",
            "3AS_16Rnd_EC20_Mag",
            "3AS_16Rnd_EC20_Mag",
            "3AS_16Rnd_EC20_Mag",
            "3AS_16Rnd_EC20_Mag",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher",
            "ls_magazine_firepuncher"
        };
        items[] = {
            "ACE_EntrenchingTool",
            "solar_60th_WristRocket_Ammo",
            "solar_60th_WristRocket_Ammo",
            "solar_60th_WristRocket_Ammo",
            "solar_60th_WristRocket_Ammo",
            "solar_60th_WristRocket_Ammo",
            "ACE_Flashlight_XL50",
            "ACE_CableTie",
            "ACE_CableTie",
            "ACE_CableTie",
            "ACE_CableTie",
            "ACE_CableTie"
        };
        respawnItems[] = {
            "ACE_EntrenchingTool",
            "solar_60th_WristRocket_Ammo",
            "solar_60th_WristRocket_Ammo",
            "solar_60th_WristRocket_Ammo",
            "solar_60th_WristRocket_Ammo",
            "solar_60th_WristRocket_Ammo",
            "ACE_Flashlight_XL50",
            "ACE_CableTie",
            "ACE_CableTie",
            "ACE_CableTie",
            "ACE_CableTie",
            "ACE_CableTie"
        };
        linkedItems[] = {
            "solar_60th_Vest_ARF",
            "solar_60th_Helmet_ARF_Base",
            "ItemMap",
            "B_UavTerminal",
            "solar_60th_Radio_CWP8",
            "ItemCompass",
            "ACE_Altimeter",
            "solar_60th_NVG_Chip"
        };
        respawnLinkedItems[] = {
            "solar_60th_Vest_ARF",
            "solar_60th_Helmet_ARF_Base",
            "ItemMap",
            "B_UavTerminal",
            "solar_60th_Radio_CWP8",
            "ItemCompass",
            "ACE_Altimeter",
            "solar_60th_NVG_Chip"
        };
    };
};

// Facewear can't be set in a unit config, so it is added when the unit spawns (unless it already has some)
class Extended_InitPost_EventHandlers {
    class solar_60th_Soldier_ARF {
        class solar_60th_facewear {
            init = "params ['_unit']; if (local _unit && {goggles _unit == ''}) then {_unit addGoggles 'solar_60th_Facewear_ARF_Flap'};";
        };
    };
};
