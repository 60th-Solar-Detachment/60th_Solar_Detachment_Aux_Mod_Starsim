/* Returns the credential-free fallback snapshot embedded in the shared addon. */

private _allowedItems =
[
    "3AS_B_CloneARC_Radio_F",
    "ACE_Altimeter",
    "ACE_CableTie",
    "ACE_EntrenchingTool",
    "ACE_Flashlight_XL50",
    "ACE_elasticBandage",
    "ACE_packingBandage",
    "ACE_splint",
    "ACE_tourniquet",
    "IDA_ARC_Plates",
    "IDA_Clone_Uniform",
    "IDA_KamaCW_PauldronARC",
    "IDA_grenade_Detonator_mag",
    "IDA_grenade_Imploder_mag",
    "IDA_grenade_Smoke_mag",
    "ItemAndroid",
    "ItemCompass",
    "ItemMap",
    "JLTS_DC17SA_flashlight",
    "Laserbatteries",
    "SEA_CloneNVG_TI",
    "SEA_Helmet_ARC",
    "WBK_HeadLampItem_Double",
    "kat_Painkiller",
    "ls_cloneBackpack_jt12",
    "ls_cloneHelmet_airborne",
    "ls_clone_electrobinocularsCommander",
    "ls_radios_cwp8",
    "ls_radios_cwp8_3",
    "ls_vest_invisible_armorLevel2",
    "mti_armoury_equipment_trooper_facewear_Heavy_Vest",
    "mti_armoury_mag_DC15A",
    "mti_armoury_mag_DC17S",
    "mti_armoury_mag_DC17s_ARC",
    "mti_armoury_mag_westarm5",
    "mti_armoury_weapon_DC15A",
    "mti_armoury_weapon_DC17S",
    "mti_armoury_weapon_DC17S_ARC",
    "mti_armoury_weapon_westarm5",
    "mti_armoury_weapons_core_ERCO",
    "mti_armoury_weapons_core_Flashlight_nomodel",
    "mti_armoury_weapons_core_HMRD_Blue"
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
                        ["displayName", "ARC Default"],
                        ["loadout", call solar_60th_fnc_getArcDefaultLoadout]
                    ],
                    createHashMapFromArray
                    [
                        ["id", "abn_default"],
                        ["displayName", "ABN Default"],
                        ["loadout", call solar_60th_fnc_getAbnDefaultLoadout]
                    ]
                ]
            ]
        ]
    ]
]
