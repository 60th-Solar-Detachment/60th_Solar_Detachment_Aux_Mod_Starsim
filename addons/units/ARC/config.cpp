class CfgPatches {
    class solar_60th_units_ARC {
        units[] = {"solar_60th_Soldier_ARC"};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_units", "solar_60th_uniform_Uniforms_ARC", "solar_60th_uniform_Backpacks"};
    };
};

class CfgVehicles {
    // 60th
    class solar_60th_Unit_Clone_ARC;
    class solar_60th_Backpack_ARC;

    // Pre-filled backpack for this role (scope 1, only used by the soldier below)
    class solar_60th_Backpack_ARC_ARCLoadout: solar_60th_Backpack_ARC {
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

    class solar_60th_Soldier_ARC: solar_60th_Unit_Clone_ARC {
        author = "Caleb";
        scope = 2;
        scopeCurator = 2;
        side = 1;
        faction = "solar_60th_faction";
        editorSubcategory = "solar_60th_edSubcat_ARC";
        displayName = "ARC Trooper";
        backpack = "solar_60th_Backpack_ARC_ARCLoadout";
        weapons[] = {
            "solar_60th_WestarM5",
            "solar_60th_DC17S",
            "solar_60th_Electrobinoculars",
            "Throw",
            "Put"
        };
        respawnWeapons[] = {
            "solar_60th_WestarM5",
            "solar_60th_DC17S",
            "solar_60th_Electrobinoculars",
            "Throw",
            "Put"
        };
        // the first magazine of each weapon's type is loaded into it; the rest are spread over uniform and vest
        magazines[] = {
            "solar_60th_3Rnd_DC17S_Flare_Purple", // loads into the DC-17S flare muzzle
            "3AS_60Rnd_EC50_Mag",
            "3AS_16Rnd_EC20_Mag",
            "Laserbatteries",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma"
        };
        respawnMagazines[] = {
            "solar_60th_3Rnd_DC17S_Flare_Purple", // loads into the DC-17S flare muzzle
            "3AS_60Rnd_EC50_Mag",
            "3AS_16Rnd_EC20_Mag",
            "Laserbatteries",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma",
            "3AS_60Rnd_EM50_RedPlasma"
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
            "solar_60th_Vest_ARC_Plates",
            "solar_60th_Helmet_ARC_Base",
            "ItemMap",
            "B_UavTerminal",
            "solar_60th_Radio_CWP8",
            "ItemCompass",
            "ACE_Altimeter",
            "solar_60th_NVG_Rangefinder"
        };
        respawnLinkedItems[] = {
            "solar_60th_Vest_ARC_Plates",
            "solar_60th_Helmet_ARC_Base",
            "ItemMap",
            "B_UavTerminal",
            "solar_60th_Radio_CWP8",
            "ItemCompass",
            "ACE_Altimeter",
            "solar_60th_NVG_Rangefinder"
        };
    };
};

// Facewear can't be set in a unit config, so it is added when the unit spawns (unless it already has some)
class Extended_InitPost_EventHandlers {
    class solar_60th_Soldier_ARC {
        class solar_60th_facewear {
            init = "params ['_unit']; if (local _unit && {goggles _unit == ''}) then {_unit addGoggles 'solar_60th_Kama_Pauldron_ARC'};";
        };
    };
};
