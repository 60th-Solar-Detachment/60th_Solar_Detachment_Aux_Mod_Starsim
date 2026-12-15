// Ported from cxsmed: Bacta Stim, Bacta Bandage, Bacta IVs, SynthFlesh Gel.
// Replacements keep the old class names (Bacta Stim is still solar_60th_Bacta_Injector) so old loadouts work
class CfgPatches {
    class solar_60th_equipment_Bacta {
        units[] = {
            "solar_60th_Item_Bacta_Injector",
            "solar_60th_Item_Bacta_Bandage",
            "solar_60th_Item_Bacta_IV_2000",
            "solar_60th_Item_Bacta_IV_1500",
            "solar_60th_Item_Bacta_IV",
            "solar_60th_Item_Bacta_IV_500",
            "solar_60th_Item_Bacta_IV_250",
            "solar_60th_Item_SynthFlesh"
        };
        weapons[] = {
            "solar_60th_Bacta_Injector",
            "solar_60th_Bacta_Bandage",
            "solar_60th_Bacta_IV_2000",
            "solar_60th_Bacta_IV_1500",
            "solar_60th_Bacta_IV",
            "solar_60th_Bacta_IV_500",
            "solar_60th_Bacta_IV_250",
            "solar_60th_SynthFlesh"
        };
        requiredVersion = 2.18;
        requiredAddons[] = {"cba_xeh", "ace_medical_treatment"};
    };
};

class Extended_PreInit_EventHandlers {
    class solar_60th_bacta {
        init = "call compileScript ['\z\solar_60th\addons\equipment\Medical\Bacta\XEH_preInit.sqf']";
    };
};

class CfgFunctions {
    class solar_60th {
        class bacta {
            file = "\z\solar_60th\addons\equipment\Medical\Bacta\functions";
            class bactaBandage {};
            class bactaBandageLocal {};
            class synthFleshCanStitch {};
            class synthFleshProgress {};
            class synthFleshTime {};
        };
    };
};

#define BACTA_IV_DESC "Universal bacta solution. Restores lost blood volume 1.25x faster than plasma."

class CfgWeapons {
    class ACE_ItemCore;
    class CBA_MiscItem_ItemInfo;
    class ACE_plasmaIV: ACE_ItemCore {
        class ItemInfo;
    };
    class ACE_plasmaIV_500;
    class ACE_plasmaIV_250;

    // hidden, replaced by SynthFlesh. kept for old loadouts
    class ACE_surgicalKit: ACE_ItemCore {
        scope = 1;
        class ItemInfo;
    };

    // Bacta Stim (class name kept from the old Bacta Injector)
    class solar_60th_Bacta_Injector: ACE_ItemCore {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Bacta Stim";
        descriptionShort = "A small vial of bacta. Fully heals the patient's whole body. Takes 2 seconds to inject.";
        descriptionUse = "Inject the bacta stim to restore health.";
        model = "\z\ace\addons\medical_treatment\data\morphine.p3d";
        picture = "\z\ace\addons\medical_treatment\ui\morphine_ca.paa";
        ACE_isMedicalItem = 1;
        class ItemInfo: CBA_MiscItem_ItemInfo {
            mass = 1;
        };
    };

    class solar_60th_Bacta_Bandage: ACE_ItemCore {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Bacta Bandage";
        descriptionShort = "Bacta-soaked bandage. Bandages every wound on a body part at once.";
        descriptionUse = "Bacta-soaked bandage. Bandages every wound on a body part at once.";
        picture = "\z\ace\addons\medical_treatment\ui\elasticBandage_ca.paa";
        model = "\z\ace\addons\medical_treatment\data\bandage.p3d";
        ACE_isMedicalItem = 1;
        class ItemInfo: CBA_MiscItem_ItemInfo {
            mass = 1;
        };
    };

    // ACE maxes out at 1000ml so these are the 1000ml bag with more mass
    class solar_60th_Bacta_IV_2000: ACE_plasmaIV {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Bacta IV (2000ml)";
        descriptionShort = BACTA_IV_DESC;
        descriptionUse = BACTA_IV_DESC;
        class ItemInfo: ItemInfo {
            mass = 20;
        };
    };
    class solar_60th_Bacta_IV_1500: ACE_plasmaIV {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Bacta IV (1500ml)";
        descriptionShort = BACTA_IV_DESC;
        descriptionUse = BACTA_IV_DESC;
        class ItemInfo: ItemInfo {
            mass = 15;
        };
    };
    class solar_60th_Bacta_IV: ACE_plasmaIV {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Bacta IV (1000ml)";
        descriptionShort = BACTA_IV_DESC;
        descriptionUse = BACTA_IV_DESC;
    };
    class solar_60th_Bacta_IV_500: ACE_plasmaIV_500 {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Bacta IV (500ml)";
        descriptionShort = BACTA_IV_DESC;
        descriptionUse = BACTA_IV_DESC;
    };
    class solar_60th_Bacta_IV_250: ACE_plasmaIV_250 {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Bacta IV (250ml)";
        descriptionShort = BACTA_IV_DESC;
        descriptionUse = BACTA_IV_DESC;
    };

    class solar_60th_SynthFlesh: ACE_surgicalKit {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] SynthFlesh Gel";
        descriptionShort = "Reusable synthetic flesh applicator. Seals bandaged wounds permanently, 2 seconds per wound.";
        descriptionUse = "Reusable synthetic flesh applicator. Seals bandaged wounds permanently, 2 seconds per wound.";
        class ItemInfo: ItemInfo {
            mass = 5;
        };
    };
};

// Ground items for Eden and Zeus
#define GROUND_ITEM(name,item,title) \
    class name: Item_Base_F { \
        author = "Caleb"; \
        scope = 2; \
        scopeCurator = 2; \
        displayName = title; \
        vehicleClass = "Items"; \
        editorCategory = "EdCat_Equipment"; \
        editorSubcategory = "EdSubcat_InventoryItems"; \
        class TransportItems { \
            class _xx_##item { \
                name = #item; \
                count = 1; \
            }; \
        }; \
    }

class CfgVehicles {
    class Item_Base_F;
    GROUND_ITEM(solar_60th_Item_Bacta_Injector,solar_60th_Bacta_Injector,"[60th] Bacta Stim");
    GROUND_ITEM(solar_60th_Item_Bacta_Bandage,solar_60th_Bacta_Bandage,"[60th] Bacta Bandage");
    GROUND_ITEM(solar_60th_Item_Bacta_IV_2000,solar_60th_Bacta_IV_2000,"[60th] Bacta IV (2000ml)");
    GROUND_ITEM(solar_60th_Item_Bacta_IV_1500,solar_60th_Bacta_IV_1500,"[60th] Bacta IV (1500ml)");
    GROUND_ITEM(solar_60th_Item_Bacta_IV,solar_60th_Bacta_IV,"[60th] Bacta IV (1000ml)");
    GROUND_ITEM(solar_60th_Item_Bacta_IV_500,solar_60th_Bacta_IV_500,"[60th] Bacta IV (500ml)");
    GROUND_ITEM(solar_60th_Item_Bacta_IV_250,solar_60th_Bacta_IV_250,"[60th] Bacta IV (250ml)");
    GROUND_ITEM(solar_60th_Item_SynthFlesh,solar_60th_SynthFlesh,"[60th] SynthFlesh Gel");
};

// ACE medical menu actions
class ace_medical_treatment_actions {
    class Morphine;
    class FieldDressing;
    class PlasmaIV;
    class SurgicalKit;

    // ACE full heal, same as zeus heal
    class solar_60th_BactaInjection: Morphine {
        displayName = "Inject Bacta Stim";
        displayNameProgress = "Injecting Bacta Stim...";
        items[] = {"solar_60th_Bacta_Injector"};
        allowedSelections[] = {"Head", "Body", "LeftArm", "RightArm", "LeftLeg", "RightLeg"};
        allowSelfTreatment = 1;
        medicRequired = 0;
        treatmentLocations = 0;
        treatmentTime = 2;
        treatmentTimeTrained = 2;
        condition = "";
        callbackSuccess = "ace_medical_treatment_fnc_fullHeal";
    };

    // ACE looks up effectiveness under Bandaging by this class name
    class solar_60th_BactaBandage: FieldDressing {
        displayName = "Bacta Bandage";
        displayNameProgress = "Applying Bacta Bandage...";
        items[] = {"solar_60th_Bacta_Bandage"};
        medicRequired = 0;
        treatmentLocations = 0;
        allowSelfTreatment = 1;
        callbackSuccess = "solar_60th_fnc_bactaBandage";
    };

    // same as plasma (medic, KAT IV, time)
    class solar_60th_BactaIV: PlasmaIV {
        displayName = "Give Bacta IV (1000ml)";
        displayNameProgress = "Transfusing Bacta...";
        items[] = {"solar_60th_Bacta_IV"};
    };
    class solar_60th_BactaIV_2000: solar_60th_BactaIV {
        displayName = "Give Bacta IV (2000ml)";
        items[] = {"solar_60th_Bacta_IV_2000"};
    };
    class solar_60th_BactaIV_1500: solar_60th_BactaIV {
        displayName = "Give Bacta IV (1500ml)";
        items[] = {"solar_60th_Bacta_IV_1500"};
    };
    class solar_60th_BactaIV_500: solar_60th_BactaIV {
        displayName = "Give Bacta IV (500ml)";
        items[] = {"solar_60th_Bacta_IV_500"};
    };
    class solar_60th_BactaIV_250: solar_60th_BactaIV {
        displayName = "Give Bacta IV (250ml)";
        items[] = {"solar_60th_Bacta_IV_250"};
    };

    // ACE surgical kit but never used up and no sutures. flat 2s per wound, ignores ACE's stitch time setting
    class solar_60th_SynthFlesh: SurgicalKit {
        displayName = "Apply SynthFlesh Gel";
        displayNameProgress = "Applying SynthFlesh Gel...";
        items[] = {"solar_60th_SynthFlesh"};
        consumeItem = 0;
        treatmentTime = "solar_60th_fnc_synthFleshTime";
        condition = "solar_60th_fnc_synthFleshCanStitch";
        callbackStart = "";
        callbackProgress = "solar_60th_fnc_synthFleshProgress";
    };
};

// empty wound classes use the bandage defaults, otherwise ACE warns for every missing one
#define WOUND(type) class type {}; class type##Minor {}; class type##Medium {}; class type##Large {}

class ace_medical_treatment {
    class Bandaging {
        class solar_60th_BactaBandage {
            effectiveness = 10;
            reopeningChance = 0.1;
            reopeningMinDelay = 120;
            reopeningMaxDelay = 200;

            WOUND(Abrasion);
            WOUND(Avulsion);
            WOUND(Contusion);
            WOUND(Crush);
            WOUND(Cut);
            WOUND(Laceration);
            WOUND(VelocityWound);
            WOUND(PunctureWound);
            WOUND(ThermalBurn);
        };
    };

    // Has to be Plasma, KAT only counts Plasma/Saline/Blood so a custom fluid does nothing.
    // 1.25x speed because KAT ignores rateCoef and splits the bag 0.2/0.8, so it's done at 0.8 of the time.
    // Plain ACE splits rateCoef the same way so 1.25 works there too
    class IV {
        class PlasmaIV;
        class solar_60th_BactaIV: PlasmaIV {
            volume = 1000;
            ratio[] = {"Plasma", 0.2, "Plasma", 0.8};
            rateCoef = 1.25;
        };
        class solar_60th_BactaIV_2000: solar_60th_BactaIV {
            volume = 2000;
        };
        class solar_60th_BactaIV_1500: solar_60th_BactaIV {
            volume = 1500;
        };
        class solar_60th_BactaIV_500: solar_60th_BactaIV {
            volume = 500;
        };
        class solar_60th_BactaIV_250: solar_60th_BactaIV {
            volume = 250;
        };
    };
};
