class CfgPatches {
    class solar_60th_opfor {
        name = "60th Solar Detachment - OPFOR";
        author = "Caleb";
        units[] = {
            // [60th] Misc Factions
            "solar_60th_opfor_Geo_Drone", "solar_60th_opfor_Geo_Guard", "solar_60th_opfor_Geo_Warrior",

            // [60th] CIS Vehicles
            "solar_60th_opfor_ScavDroid", "solar_60th_opfor_AGTRaptor", "solar_60th_opfor_Prowler",
            "solar_60th_opfor_FCP", "solar_60th_opfor_NavalGun", "solar_60th_opfor_NavalGun_180",
            "solar_60th_opfor_J1ProtonCannon", "solar_60th_opfor_J1ProtonCannon_Legged", "solar_60th_opfor_Mortar",
            "solar_60th_opfor_TurretDroid", "solar_60th_opfor_RadarDish", "solar_60th_opfor_RadarDish_Desert",
            "solar_60th_opfor_RadarDish_Woodland", "solar_60th_opfor_FlakCannon", "solar_60th_opfor_J10s",
            "solar_60th_opfor_OG9Turret", "solar_60th_opfor_ParticleCannon", "solar_60th_opfor_FieldCannon",
            "solar_60th_opfor_Octuptarra_Static", "solar_60th_opfor_Octuptarra_Static_Magna", "solar_60th_opfor_Octuptarra_Static_Torpedo",
            "solar_60th_opfor_TriFighter", "solar_60th_opfor_Vulture", "solar_60th_opfor_Vulture_AA", "solar_60th_opfor_Vulture_CAS",
            "solar_60th_opfor_CombatSpeeder", "solar_60th_opfor_Fliknot", "solar_60th_opfor_AST",
            "solar_60th_opfor_PAC", "solar_60th_opfor_SAC", "solar_60th_opfor_SAC_Repair", "solar_60th_opfor_MTT",
            "solar_60th_opfor_AAT", "solar_60th_opfor_AAT_Red", "solar_60th_opfor_AdvancedDSD",
            "solar_60th_opfor_HeavyAAT_Flamer", "solar_60th_opfor_HeavyAAT_Shield", "solar_60th_opfor_HeavyAAT_Defoliator",
            "solar_60th_opfor_GAT", "solar_60th_opfor_GAT_Light",
            "solar_60th_opfor_Hailfire_AT", "solar_60th_opfor_Hailfire_SAM", "solar_60th_opfor_Hailfire_Rocket",
            "solar_60th_opfor_N99", "solar_60th_opfor_N99_Canister", "solar_60th_opfor_HAGM",
            "solar_60th_opfor_Octuptarra", "solar_60th_opfor_Octuptarra_Magna", "solar_60th_opfor_Octuptarra_Torpedo",
            "solar_60th_opfor_HMP_Gunship", "solar_60th_opfor_HMP_Transport",
            "solar_60th_opfor_MAF_Gunship", "solar_60th_opfor_MAF_Transport", "solar_60th_opfor_Dropship",

            // [60th] CIS
            "solar_60th_opfor_Droideka", "solar_60th_opfor_Droideka_NoShield", "solar_60th_opfor_Droideka_Junk",
            "solar_60th_opfor_Droideka_Junk_NoShield", "solar_60th_opfor_Droideka_Sniper",
            "solar_60th_opfor_B1_UAV", "solar_60th_opfor_B1_Rocket", "solar_60th_opfor_B2", "solar_60th_opfor_B2_Junk",
            "solar_60th_opfor_BX", "solar_60th_opfor_BX_Command", "solar_60th_opfor_BX_Sniper",
            "solar_60th_opfor_BX_Security", "solar_60th_opfor_BX_Diplomat",
            "solar_60th_opfor_B1", "solar_60th_opfor_B1_AR", "solar_60th_opfor_B1_AT", "solar_60th_opfor_B1_Commander",
            "solar_60th_opfor_B1_OOM9", "solar_60th_opfor_B1_Marine", "solar_60th_opfor_B1_Crew", "solar_60th_opfor_B1_Pilot",
            "solar_60th_opfor_TSeries", "solar_60th_opfor_TSeries_Green", "solar_60th_opfor_TSeries_Red", "solar_60th_opfor_TSeries_TV24",
            "solar_60th_opfor_CIS_Light", "solar_60th_opfor_CIS_Heavy", "solar_60th_opfor_CIS_Medic", "solar_60th_opfor_CIS_Officer",

            // [60th] Training OPFOR
            "solar_60th_opfor_B1_Sim", "solar_60th_opfor_B2_Sim", "solar_60th_opfor_BX_Sim",

            // [60th] Static Units
            "solar_60th_opfor_static_Geo_Drone", "solar_60th_opfor_static_Geo_Guard", "solar_60th_opfor_static_Geo_Warrior",
            "solar_60th_opfor_static_Droideka", "solar_60th_opfor_static_Droideka_NoShield", "solar_60th_opfor_static_Droideka_Junk",
            "solar_60th_opfor_static_Droideka_Junk_NoShield", "solar_60th_opfor_static_Droideka_Sniper",
            "solar_60th_opfor_static_B1_UAV", "solar_60th_opfor_static_B1_Rocket", "solar_60th_opfor_static_B2", "solar_60th_opfor_static_B2_Junk",
            "solar_60th_opfor_static_BX", "solar_60th_opfor_static_BX_Command", "solar_60th_opfor_static_BX_Sniper",
            "solar_60th_opfor_static_BX_Security", "solar_60th_opfor_static_BX_Diplomat",
            "solar_60th_opfor_static_B1", "solar_60th_opfor_static_B1_AR", "solar_60th_opfor_static_B1_AT", "solar_60th_opfor_static_B1_Commander",
            "solar_60th_opfor_static_B1_OOM9", "solar_60th_opfor_static_B1_Marine", "solar_60th_opfor_static_B1_Crew", "solar_60th_opfor_static_B1_Pilot",
            "solar_60th_opfor_static_TSeries", "solar_60th_opfor_static_TSeries_Green", "solar_60th_opfor_static_TSeries_Red", "solar_60th_opfor_static_TSeries_TV24",
            "solar_60th_opfor_static_CIS_Light", "solar_60th_opfor_static_CIS_Heavy", "solar_60th_opfor_static_CIS_Medic", "solar_60th_opfor_static_CIS_Officer",
            "solar_60th_opfor_static_B1_Sim", "solar_60th_opfor_static_B2_Sim", "solar_60th_opfor_static_BX_Sim"
        };
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {
            "cba_xeh",
            "solar_60th_vehicles",
            // 3AS
            "3AS_Static_FCP", "3AS_CIS_Static_Naval_Gun", "3AS_Static_J1_Proton_Cannon", "3AS_Mortar",
            "3AS_Static_FlakCannon", "3AS_CIS_Static_J10s", "3AS_OG9_Static", "3AS_Static_ParticleCannon",
            "3AS_Static_FieldCannon", "3AS_CIS_Walkers_Octopara", "3AS_Tri_Fighter", "3AS_Vulture",
            "3AS_CIS_Wheeled_Combat_Speeder", "3AS_CIS_Wheeled_Fliknot", "3AS_CIS_Wheeled_PAC", "3AS_MTT",
            "3AS_AAT", "3AS_ADSD", "3AS_CIS_Armor_HeavyAAT", "3AS_GAT", "3AS_Hailfire", "3AS_N99", "3AS_HAAG",
            "3AS_HMP", "3AS_CIS_Heli_MAF", "3AS_Drones_ScavDrone", "3AS_Deka",
            "TAS_Characters_Droids_B1Series", "3AS_Characters_Droids_TSeries", "3AS_CIS_Infantry",
            // Legion Studios
            "ls_vehicles_turretdroid", "ls_vehicles_radardish", "ls_vehicles_agt", "ls_vehicles_ast",
            "ls_vehicles_cisdropship", "ls_characters_droid",
            // WebKnight Droids, JLTS, StarForge Armory
            "WBK_Droids_3AS", "WBK_Droids_LS", "JLTS_drones_prowler", "SFA_Geo_Equipment"
        };
    };
};


// Five OPFOR factions in Eden and Zeus, each split into the subcategories below. [60th] Static Units reuses the
// infantry subcategories, with PATH disabled so they hold their spot but still turn and shoot (for dev and training ranges)
class CfgFactionClasses {
    class solar_60th_opfor_cis {
        displayName = "[60th] CIS";
        priority = 1;
        side = 0;
        icon = "\z\solar_60th\addons\data\60th_sd_logo_ca.paa";
    };
    class solar_60th_opfor_cisVehicles {
        displayName = "[60th] CIS Vehicles";
        priority = 2;
        side = 0;
        icon = "\z\solar_60th\addons\data\60th_sd_logo_ca.paa";
    };
    class solar_60th_opfor_misc {
        displayName = "[60th] Misc Factions";
        priority = 3;
        side = 0;
        icon = "\z\solar_60th\addons\data\60th_sd_logo_ca.paa";
    };
    class solar_60th_opfor_training {
        displayName = "[60th] Training OPFOR";
        priority = 4;
        side = 0;
        icon = "\z\solar_60th\addons\data\60th_sd_logo_ca.paa";
    };
    class solar_60th_opfor_static {
        displayName = "[60th] Static Units";
        priority = 5;
        side = 0;
        icon = "\z\solar_60th\addons\data\60th_sd_logo_ca.paa";
    };
};

class CfgEditorSubcategories {
    // [60th] Misc Factions
    class solar_60th_edSubcat_OPFOR_Geonosian { displayName = "Geonosian"; };

    // [60th] CIS Vehicles
    class solar_60th_edSubcat_OPFOR_Drones { displayName = "Drones"; };
    class solar_60th_edSubcat_OPFOR_Statics { displayName = "Statics"; };
    class solar_60th_edSubcat_OPFOR_Fighter { displayName = "Fighter"; };
    class solar_60th_edSubcat_OPFOR_Speeder { displayName = "Speeder"; };
    class solar_60th_edSubcat_OPFOR_Transports { displayName = "Transports"; };
    class solar_60th_edSubcat_OPFOR_Tanks { displayName = "Tanks"; };
    class solar_60th_edSubcat_OPFOR_Walkers { displayName = "Walkers"; };
    class solar_60th_edSubcat_OPFOR_Helicopters { displayName = "Helicopters"; };

    // [60th] CIS
    class solar_60th_edSubcat_OPFOR_Droideka { displayName = "Droideka"; };
    class solar_60th_edSubcat_OPFOR_SpecialDroids { displayName = "Special Droids"; };
    class solar_60th_edSubcat_OPFOR_B1 { displayName = "B1s"; };
    class solar_60th_edSubcat_OPFOR_TacticalDroids { displayName = "Tactical Droids"; };
    class solar_60th_edSubcat_OPFOR_HumanDivision { displayName = "Human Division"; };

    // [60th] Training OPFOR
    class solar_60th_edSubcat_OPFOR_TrainingDroids { displayName = "Training Droids"; };
};

class CfgFunctions {
    class solar_60th {
        class opfor {
            file = "\z\solar_60th\addons\opfor\functions";
            class opforStaticInit {};
        };
    };
};

// solar_60th_disablePath on the static classes is what the function checks for
class Extended_InitPost_EventHandlers {
    class AllVehicles {
        class solar_60th_opfor_static {
            init = "_this call solar_60th_fnc_opforStaticInit";
        };
    };
};

// Vehicles keep their parent's droid crew, which is already OPFOR
#define OPFOR_UNIT(NAME,PARENT,DISPLAY,FACTION,SUBCAT) \
    class solar_60th_opfor_##NAME: PARENT { \
        author = "Caleb"; \
        scope = 2; \
        scopeCurator = 2; \
        side = 0; \
        faction = #FACTION; \
        editorSubcategory = #SUBCAT; \
        displayName = DISPLAY; \
    };

// [60th] Static Units copy of an OPFOR_UNIT, keeping its name and subcategory
#define STATIC_UNIT(NAME) \
    class solar_60th_opfor_static_##NAME: solar_60th_opfor_##NAME { \
        faction = "solar_60th_opfor_static"; \
        solar_60th_disablePath = 1; \
    };

class CfgVehicles {
    // ===== [60th] Misc Factions =====

    // Geonosian (StarForge Armory)
    class SFA_Geonosian_Drone_OPFOR;
    class SFA_Geonosian_Guard_OPFOR;
    class SFA_Geonosian_Warrior_OPFOR;
    OPFOR_UNIT(Geo_Drone,SFA_Geonosian_Drone_OPFOR,"Geonosian Drone",solar_60th_opfor_misc,solar_60th_edSubcat_OPFOR_Geonosian)
    OPFOR_UNIT(Geo_Guard,SFA_Geonosian_Guard_OPFOR,"Geonosian Guard",solar_60th_opfor_misc,solar_60th_edSubcat_OPFOR_Geonosian)
    OPFOR_UNIT(Geo_Warrior,SFA_Geonosian_Warrior_OPFOR,"Geonosian Warrior",solar_60th_opfor_misc,solar_60th_edSubcat_OPFOR_Geonosian)

    // ===== [60th] CIS Vehicles =====

    // Drones (3AS, Legion Studios, JLTS)
    class 3as_CIS_ScavDroid;
    class ls_vehicle_agtRaptor;
    class JLTS_UAV_prowler_cis;
    OPFOR_UNIT(ScavDroid,3as_CIS_ScavDroid,"Scavenger Droid",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Drones)
    OPFOR_UNIT(AGTRaptor,ls_vehicle_agtRaptor,"AGT Raptor",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Drones)
    OPFOR_UNIT(Prowler,JLTS_UAV_prowler_cis,"Prowler 1000",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Drones)

    // Statics (3AS, Legion Studios)
    class 3AS_CIS_FCP;
    class 3AS_CIS_Naval_Gun;
    class 3AS_CIS_Naval_Gun_180;
    class 3AS_J1_Proton_Cannon;
    class 3AS_J1_Proton_Legged;
    class 3AS_CIS_Mortar;
    class ls_vehicle_turretDroid_cis;
    class ls_vehicle_radarDish_opfor;
    class ls_vehicle_radarDish_desert_opfor;
    class ls_vehicle_radarDish_woodland_opfor;
    class 3as_FlakCannon;
    class 3AS_J10s_F;
    class 3AS_OG9Turret;
    class 3as_ParticleCannon;
    class 3AS_FieldCannon;
    class 3AS_Octuptarra_Static_Combat_F;
    class 3AS_Octuptarra_Static_Magna_F;
    class 3AS_Octuptarra_Static_Torpedo_F;
    OPFOR_UNIT(FCP,3AS_CIS_FCP,"Forward Command Post",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(NavalGun,3AS_CIS_Naval_Gun,"Naval Gun",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(NavalGun_180,3AS_CIS_Naval_Gun_180,"Naval Gun (Inverted)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(J1ProtonCannon,3AS_J1_Proton_Cannon,"J-1 Proton Cannon",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(J1ProtonCannon_Legged,3AS_J1_Proton_Legged,"J-1 Proton Cannon (Legged)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(Mortar,3AS_CIS_Mortar,"Mortar",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(TurretDroid,ls_vehicle_turretDroid_cis,"Turret Droid",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(RadarDish,ls_vehicle_radarDish_opfor,"Radar Dish",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(RadarDish_Desert,ls_vehicle_radarDish_desert_opfor,"Radar Dish (Desert)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(RadarDish_Woodland,ls_vehicle_radarDish_woodland_opfor,"Radar Dish (Woodland)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(FlakCannon,3as_FlakCannon,"Flak Cannon",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(J10s,3AS_J10s_F,"J-10s Blaster Turret",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(OG9Turret,3AS_OG9Turret,"OG-9 Turret",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(ParticleCannon,3as_ParticleCannon,"Particle Cannon",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(FieldCannon,3AS_FieldCannon,"Field Cannon",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(Octuptarra_Static,3AS_Octuptarra_Static_Combat_F,"Octuptarra (Static)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(Octuptarra_Static_Magna,3AS_Octuptarra_Static_Magna_F,"Octuptarra Magna (Static)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)
    OPFOR_UNIT(Octuptarra_Static_Torpedo,3AS_Octuptarra_Static_Torpedo_F,"Octuptarra Torpedo (Static)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Statics)

    // Fighter (3AS)
    class 3AS_Tri_Fighter_DynamicLoadout;
    class 3AS_CIS_Vulture_F;
    class 3AS_CIS_Vulture_AA_F;
    class 3AS_CIS_Vulture_CAS_F;
    OPFOR_UNIT(TriFighter,3AS_Tri_Fighter_DynamicLoadout,"Tri-Fighter",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Fighter)
    OPFOR_UNIT(Vulture,3AS_CIS_Vulture_F,"Vulture Droid",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Fighter)
    OPFOR_UNIT(Vulture_AA,3AS_CIS_Vulture_AA_F,"Vulture Droid (AA)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Fighter)
    OPFOR_UNIT(Vulture_CAS,3AS_CIS_Vulture_CAS_F,"Vulture Droid (CAS)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Fighter)

    // Speeder (3AS, Legion Studios)
    class 3AS_Combat_Speeder_F;
    class 3AS_Fliknot_F;
    class ls_vehicle_ast;
    OPFOR_UNIT(CombatSpeeder,3AS_Combat_Speeder_F,"Combat Speeder",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Speeder)
    OPFOR_UNIT(Fliknot,3AS_Fliknot_F,"Fliknot Speeder Bike",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Speeder)
    OPFOR_UNIT(AST,ls_vehicle_ast,"Armored Scout Tank",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Speeder)

    // Transports (3AS)
    class 3AS_PAC_F;
    class 3AS_SAC_F;
    class 3AS_SAC_Repair_F;
    class 3AS_MTT;
    OPFOR_UNIT(PAC,3AS_PAC_F,"Platoon Assault Craft",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Transports)
    OPFOR_UNIT(SAC,3AS_SAC_F,"Squad Attack Craft",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Transports)
    OPFOR_UNIT(SAC_Repair,3AS_SAC_Repair_F,"Squad Repair Craft",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Transports)
    OPFOR_UNIT(MTT,3AS_MTT,"MTT",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Transports)

    // Tanks (3AS)
    class 3AS_AAT;
    class 3AS_AAT_Red;
    class 3AS_Advanced_DSD;
    class 3AS_Heavy_AAT_Flamer_F;
    class 3AS_Heavy_AAT_Shield_F;
    class 3AS_Heavy_AAT_Defoliator_F;
    class 3AS_GAT;
    class 3AS_GAT_Light;
    class 3AS_Hailfire_AT;
    class 3AS_Hailfire_SAM;
    class 3AS_Hailfire_Rocket;
    class 3AS_N99;
    class 3AS_N99_Canister;
    class 3AS_HAGM_Tan;
    OPFOR_UNIT(AAT,3AS_AAT,"AAT",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)
    OPFOR_UNIT(AAT_Red,3AS_AAT_Red,"Heavy AAT",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)
    OPFOR_UNIT(AdvancedDSD,3AS_Advanced_DSD,"Advanced DSD (Walking)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)
    OPFOR_UNIT(HeavyAAT_Flamer,3AS_Heavy_AAT_Flamer_F,"Flamer Tank",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)
    OPFOR_UNIT(HeavyAAT_Shield,3AS_Heavy_AAT_Shield_F,"Shield Tank",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)
    OPFOR_UNIT(HeavyAAT_Defoliator,3AS_Heavy_AAT_Defoliator_F,"Defoliator Tank",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)
    OPFOR_UNIT(GAT,3AS_GAT,"GAT Heavy",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)
    OPFOR_UNIT(GAT_Light,3AS_GAT_Light,"GAT Light",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)
    OPFOR_UNIT(Hailfire_AT,3AS_Hailfire_AT,"IG-223 Hailfire (Barrage)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)
    OPFOR_UNIT(Hailfire_SAM,3AS_Hailfire_SAM,"IG-225 Hailfire (Anti-Air)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)
    OPFOR_UNIT(Hailfire_Rocket,3AS_Hailfire_Rocket,"IG-226 Hailfire (Rocket Artillery)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)
    OPFOR_UNIT(N99,3AS_N99,"NR-N99 Persuader",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)
    OPFOR_UNIT(N99_Canister,3AS_N99_Canister,"NR-N99C Persuader",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)
    OPFOR_UNIT(HAGM,3AS_HAGM_Tan,"HAG-M Artillery Tank",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Tanks)

    // Walkers (3AS)
    class 3AS_Octuptarra_Combat_F;
    class 3AS_Octuptarra_Magna_F;
    class 3AS_Octuptarra_Torpedo_F;
    OPFOR_UNIT(Octuptarra,3AS_Octuptarra_Combat_F,"Octuptarra",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Walkers)
    OPFOR_UNIT(Octuptarra_Magna,3AS_Octuptarra_Magna_F,"Octuptarra Magna",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Walkers)
    OPFOR_UNIT(Octuptarra_Torpedo,3AS_Octuptarra_Torpedo_F,"Octuptarra Torpedo",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Walkers)

    // Helicopters (3AS, Legion Studios)
    class 3AS_HMP_Gunship;
    class 3AS_HMP_Transport;
    class 3AS_MAF_Gunship_F;
    class 3AS_MAF_Transport_F;
    class ls_vehicle_cisDropship;
    OPFOR_UNIT(HMP_Gunship,3AS_HMP_Gunship,"HMP (Gunship)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Helicopters)
    OPFOR_UNIT(HMP_Transport,3AS_HMP_Transport,"HMP (Transport)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Helicopters)
    OPFOR_UNIT(MAF_Gunship,3AS_MAF_Gunship_F,"MAF (Gunship)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Helicopters)
    OPFOR_UNIT(MAF_Transport,3AS_MAF_Transport_F,"MAF (Transport)",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Helicopters)
    OPFOR_UNIT(Dropship,ls_vehicle_cisDropship,"CIS Dropship",solar_60th_opfor_cisVehicles,solar_60th_edSubcat_OPFOR_Helicopters)

    // ===== [60th] CIS =====

    // Droideka (Legion Studios, 3AS)
    class ls_droid_droideka;
    class ls_droid_droideka_noShield;
    class ls_droid_droideka_junkyard;
    class ls_droid_droideka_noShield_junkyard;
    class 3AS_Deka_Static_Sniper;
    OPFOR_UNIT(Droideka,ls_droid_droideka,"Droideka",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_Droideka)
    OPFOR_UNIT(Droideka_NoShield,ls_droid_droideka_noShield,"Droideka (No Shield)",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_Droideka)
    OPFOR_UNIT(Droideka_Junk,ls_droid_droideka_junkyard,"Droideka (Junkyard)",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_Droideka)
    OPFOR_UNIT(Droideka_Junk_NoShield,ls_droid_droideka_noShield_junkyard,"Droideka (Junkyard No Shield)",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_Droideka)
    OPFOR_UNIT(Droideka_Sniper,3AS_Deka_Static_Sniper,"Droideka Sniper",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_Droideka)

    // Special Droids (WebKnight Droids)
    class WBK_3AS_B1_UAV;
    class WBK_3AS_B1_Rocket;
    class WBK_LS_B2;
    class WBK_LS_B2_Junk;
    class WBK_LS_BX;
    class WBK_LS_BX_Command;
    class WBK_LS_BX_Sniper;
    class WBK_LS_BX_Security;
    class WBK_LS_BX_Diplomat;
    OPFOR_UNIT(B1_UAV,WBK_3AS_B1_UAV,"B1 Battle Droid (UAV)",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_SpecialDroids)
    OPFOR_UNIT(B1_Rocket,WBK_3AS_B1_Rocket,"B1 Battle Droid (Rocket)",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_SpecialDroids)
    OPFOR_UNIT(B2,WBK_LS_B2,"B2 Super Battle Droid",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_SpecialDroids)
    OPFOR_UNIT(B2_Junk,WBK_LS_B2_Junk,"B2 Super Battle Droid (Junkyard)",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_SpecialDroids)
    OPFOR_UNIT(BX,WBK_LS_BX,"BX Commando",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_SpecialDroids)
    OPFOR_UNIT(BX_Command,WBK_LS_BX_Command,"BX Commando Squad Lead",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_SpecialDroids)
    OPFOR_UNIT(BX_Sniper,WBK_LS_BX_Sniper,"BX Commando Sniper",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_SpecialDroids)
    OPFOR_UNIT(BX_Security,WBK_LS_BX_Security,"BX Commando Security",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_SpecialDroids)
    OPFOR_UNIT(BX_Diplomat,WBK_LS_BX_Diplomat,"BX Commando Diplomat",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_SpecialDroids)

    // B1s (3AS)
    class TAS_Droid_B1_E5;
    class TAS_Droid_B1_AR;
    class TAS_Droid_B1_AT;
    class TAS_Droid_B1_Commander;
    class TAS_Droid_B1_OOM9;
    class TAS_Droid_B1_Marine;
    class TAS_Droid_B1_Crew;
    class TAS_Droid_B1_Pilot;
    OPFOR_UNIT(B1,TAS_Droid_B1_E5,"B1 Battle Droid",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_B1)
    OPFOR_UNIT(B1_AR,TAS_Droid_B1_AR,"B1 Battle Droid (AR)",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_B1)
    OPFOR_UNIT(B1_AT,TAS_Droid_B1_AT,"B1 Battle Droid (AT)",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_B1)
    OPFOR_UNIT(B1_Commander,TAS_Droid_B1_Commander,"B1 Commander",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_B1)
    OPFOR_UNIT(B1_OOM9,TAS_Droid_B1_OOM9,"B1 OOM-9",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_B1)
    OPFOR_UNIT(B1_Marine,TAS_Droid_B1_Marine,"B1 Marine",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_B1)
    OPFOR_UNIT(B1_Crew,TAS_Droid_B1_Crew,"B1 Crew",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_B1)
    OPFOR_UNIT(B1_Pilot,TAS_Droid_B1_Pilot,"B1 Pilot",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_B1)

    // Tactical Droids (3AS)
    class 3AS_CIS_TS_F;
    class 3AS_CIS_TS_Green;
    class 3AS_CIS_TS_Red;
    class 3AS_CIS_TS_TV24;
    OPFOR_UNIT(TSeries,3AS_CIS_TS_F,"T-Series Tactical Droid",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_TacticalDroids)
    OPFOR_UNIT(TSeries_Green,3AS_CIS_TS_Green,"T-Series Tactical Droid (Green)",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_TacticalDroids)
    OPFOR_UNIT(TSeries_Red,3AS_CIS_TS_Red,"T-Series Tactical Droid (Red)",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_TacticalDroids)
    OPFOR_UNIT(TSeries_TV24,3AS_CIS_TS_TV24,"T-Series Tactical Droid (TV-24)",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_TacticalDroids)

    // Human Division (3AS)
    class 3AS_U_CIS_Light;
    class 3AS_U_CIS_Heavy;
    class 3AS_U_CIS_Medic;
    class 3AS_U_CIS_Officer;
    OPFOR_UNIT(CIS_Light,3AS_U_CIS_Light,"CIS Trooper",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_HumanDivision)
    OPFOR_UNIT(CIS_Heavy,3AS_U_CIS_Heavy,"CIS Heavy Trooper",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_HumanDivision)
    OPFOR_UNIT(CIS_Medic,3AS_U_CIS_Medic,"CIS Medic",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_HumanDivision)
    OPFOR_UNIT(CIS_Officer,3AS_U_CIS_Officer,"CIS Officer",solar_60th_opfor_cis,solar_60th_edSubcat_OPFOR_HumanDivision)

    // ===== [60th] Training OPFOR =====

    // Training Droids (Legion Studios, WebKnight Droids)
    class ls_droid_b1_simulation;
    class WBK_LS_B2_Sim;
    class WBK_LS_BX_Sim;
    OPFOR_UNIT(B1_Sim,ls_droid_b1_simulation,"B1 Battle Droid (Simulation)",solar_60th_opfor_training,solar_60th_edSubcat_OPFOR_TrainingDroids)
    OPFOR_UNIT(B2_Sim,WBK_LS_B2_Sim,"B2 Super Battle Droid (Simulation)",solar_60th_opfor_training,solar_60th_edSubcat_OPFOR_TrainingDroids)
    OPFOR_UNIT(BX_Sim,WBK_LS_BX_Sim,"BX Commando (Simulation)",solar_60th_opfor_training,solar_60th_edSubcat_OPFOR_TrainingDroids)

    // ===== [60th] Static Units =====

    // Geonosian
    STATIC_UNIT(Geo_Drone)
    STATIC_UNIT(Geo_Guard)
    STATIC_UNIT(Geo_Warrior)

    // Droideka
    STATIC_UNIT(Droideka)
    STATIC_UNIT(Droideka_NoShield)
    STATIC_UNIT(Droideka_Junk)
    STATIC_UNIT(Droideka_Junk_NoShield)
    STATIC_UNIT(Droideka_Sniper)

    // Special Droids
    STATIC_UNIT(B1_UAV)
    STATIC_UNIT(B1_Rocket)
    STATIC_UNIT(B2)
    STATIC_UNIT(B2_Junk)
    STATIC_UNIT(BX)
    STATIC_UNIT(BX_Command)
    STATIC_UNIT(BX_Sniper)
    STATIC_UNIT(BX_Security)
    STATIC_UNIT(BX_Diplomat)

    // B1s
    STATIC_UNIT(B1)
    STATIC_UNIT(B1_AR)
    STATIC_UNIT(B1_AT)
    STATIC_UNIT(B1_Commander)
    STATIC_UNIT(B1_OOM9)
    STATIC_UNIT(B1_Marine)
    STATIC_UNIT(B1_Crew)
    STATIC_UNIT(B1_Pilot)

    // Tactical Droids
    STATIC_UNIT(TSeries)
    STATIC_UNIT(TSeries_Green)
    STATIC_UNIT(TSeries_Red)
    STATIC_UNIT(TSeries_TV24)

    // Human Division
    STATIC_UNIT(CIS_Light)
    STATIC_UNIT(CIS_Heavy)
    STATIC_UNIT(CIS_Medic)
    STATIC_UNIT(CIS_Officer)

    // Training Droids
    STATIC_UNIT(B1_Sim)
    STATIC_UNIT(B2_Sim)
    STATIC_UNIT(BX_Sim)
};
