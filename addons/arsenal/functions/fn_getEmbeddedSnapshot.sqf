/* Returns the credential-free fallback snapshot embedded in the shared addon. */

private _allowedItems =
[
    "3AS_10Rnd_EC100_Mag",
    "3AS_10Rnd_EC30_Pellets",
    "3AS_10Rnd_ESlug_Mag",
    "3AS_16Rnd_EC20_Mag",
    "3AS_32Rnd_EC20_Dual_Mag",
    "3AS_45Rnd_EC50_Mag",
    "3AS_60Rnd_EC50_Mag",
    "3AS_bipod_DC15X_F",
    "3AS_bipod_VK38X_F",
    "3AS_Imp_Optic_3",
    "3AS_optic_DC15X_F",
    "ACE_Altimeter",
    "ACE_CableTie",
    "ACE_DBAL_A3_Red",
    "ACE_DefusalKit",
    "ACE_EntrenchingTool",
    "ACE_epinephrine",
    "ACE_Flashlight_XL50",
    "ACE_Fortify",
    "ACE_elasticBandage",
    "ace_marker_flags_green",
    "ace_marker_flags_red",
    "ACE_morphine",
    "ACE_packingBandage",
    "ACE_splint",
    "ACE_surgicalKit",
    "ACE_tourniquet",
    "ACE_Tripod",
    "HX_AT_Mine_Mag",
    "IDA_grenade_Detonator_mag",
    "IDA_grenade_Imploder_mag",
    "IDA_grenade_Penetrator_mag",
    "IDA_grenade_Smoke_mag",
    "IDA_grenade_Sonic_mag",
    "ItemAndroid",
    "ItemCompass",
    "ItemGPS",
    "ItemMap",
    "kat_accuvac",
    "kat_bloodIV_O_N",
    "kat_bloodIV_O_N_500",
    "kat_Carbonate",
    "kat_chestSeal",
    "kat_EACA",
    "kat_IO_FAST",
    "kat_IV_16",
    "kat_larynx",
    "kat_naloxone",
    "kat_Painkiller",
    "kat_X_AED",
    "Laserbatteries",
    "ls_clone_electrobinoculars",
    "ls_magazine_firepuncher",
    "ls_radios_cwp8",
    "RRI_AllKitTool",
    "rri_armoury_mag_autoturret_packed",
    "rri_armoury_mag_breaching_charge",
    "rri_armoury_mag_detpack",
    "rri_armoury_mag_ec01",
    "rri_armoury_mag_med",
    "rri_armoury_mag_satchelCharge",
    "rri_armoury_props_misc_clacker_item",
    "RRI_Detector",
    "ShieldGrenade_Mag",
    "solar_60th_Backpack_ARC",
    "solar_60th_DC15A",
    "solar_60th_DC15X",
    "solar_60th_DC17S",
    "solar_60th_DC17S_Dual",
    "solar_60th_3Rnd_DC17S_Flare_Purple",
    "solar_60th_DP23",
    "solar_60th_Firepuncher",
    "solar_60th_Harness_Airborne",
    "solar_60th_Harness_Scout",
    "solar_60th_Helmet_Airborne_Base",
    "solar_60th_Helmet_ARC_Base",
    "solar_60th_Helmet_ARF",
    "solar_60th_Jetpack_JT12",
    "solar_60th_Kama_Pauldron_ARC",
    "solar_60th_muzzle_DC17S_Suppressor",
    "solar_60th_NVG_Macro",
    "solar_60th_NVG_Rangefinder",
    "solar_60th_NVG_Specialist",
    "solar_60th_ScoutPack",
    "solar_60th_Uniform_Clone_Airborne",
    "solar_60th_Uniform_Clone_ARC",
    "solar_60th_Uniform_Clone_ARF",
    "solar_60th_Vest_Airborne",
    "solar_60th_Vest_ARC_Plates",
    "solar_60th_Vest_ARF",
    "solar_60th_WestarM5",
    "solar_60th_WristRocket_Ammo",
    "ToolKit",
    "WBK_HeadLampItem_Double"
];

createHashMapFromArray
[
    ["schemaVersion", 1],
    ["profile", createHashMapFromArray
        [
            ["key", "sd60-default"],
            ["displayName", "60th"]
        ]
    ],
    ["revision", createHashMapFromArray
        [
            ["number", 1],
            ["publishedAt", "2026-09-26T00:00:00.000Z"],
            ["sha256", "0000000000000000000000000000000000000000000000000000000000000000"]
        ]
    ],
    ["arsenal", createHashMapFromArray
        [
            ["allowedItems", _allowedItems],
            ["kits",
                [
                    createHashMapFromArray
                    [
                        ["id", "arc_default"],
                        ["displayName", "ARC"],
                        ["loadout", call solar_60th_fnc_getArcDefaultLoadout]
                    ],
                    createHashMapFromArray
                    [
                        ["id", "abn_default"],
                        ["displayName", "Airborne"],
                        ["loadout", call solar_60th_fnc_getAbnDefaultLoadout]
                    ],
                    createHashMapFromArray
                    [
                        ["id", "arf_default"],
                        ["displayName", "ARF"],
                        ["loadout", call solar_60th_fnc_getArfDefaultLoadout]
                    ],
                    createHashMapFromArray
                    [
                        ["id", "combat_engineer_default"],
                        ["displayName", "Combat Engineer"],
                        ["loadout", call solar_60th_fnc_getCombatEngineerDefaultLoadout]
                    ],
                    createHashMapFromArray
                    [
                        ["id", "medic_default"],
                        ["displayName", "Medic"],
                        ["loadout", call solar_60th_fnc_getMedicDefaultLoadout]
                    ],
                    createHashMapFromArray
                    [
                        ["id", "marksman_default"],
                        ["displayName", "Marksman"],
                        ["loadout", call solar_60th_fnc_getMarksmanDefaultLoadout]
                    ],
                    createHashMapFromArray
                    [
                        ["id", "cqc_default"],
                        ["displayName", "CQC"],
                        ["loadout", call solar_60th_fnc_getCqcDefaultLoadout]
                    ]
                ]
            ]
        ]
    ]
]
