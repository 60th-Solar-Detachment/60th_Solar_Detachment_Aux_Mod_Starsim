/* Author: NiklasKy
 * Defines the kit menu using only loadouts packaged in this aux mod.
 * Keep IDs stable; edit the corresponding get*DefaultLoadout function to update a kit.
 */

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
