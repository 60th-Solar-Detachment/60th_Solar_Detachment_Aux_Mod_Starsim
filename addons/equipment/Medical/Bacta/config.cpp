class CfgPatches {
    class solar_60th_equipment_Bacta {
        units[] = {};
        weapons[] = {"solar_60th_Bacta_Injector", "solar_60th_Bacta_Bandage", "solar_60th_Bacta_IV", "solar_60th_Bacta_IV_500", "solar_60th_Bacta_IV_250"};
        requiredVersion = 2.02;
        requiredAddons[] = {"ace_medical_treatment", "IDA_Medical"};
    };
};

class CfgWeapons {
    // ACE
    class ACE_morphine;
    class ACE_salineIV;
    class ACE_salineIV_500;
    class ACE_salineIV_250;
    // IDA
    class IDA_BactaBandage;

    class solar_60th_Bacta_Injector: ACE_morphine {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Bacta Injector";
        descriptionShort = "Fully heals the patient. Takes 2 seconds to inject.";
        ace_medical_isMedicalItem = 1;
    };

    // Same bandage as IDA's Bacta Bandage, under the 60th name
    class solar_60th_Bacta_Bandage: IDA_BactaBandage {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Bacta Bandage";
        descriptionShort = "Bacta-soaked bandage. Closes any wound well, but wounds can reopen.";
        ace_medical_isMedicalItem = 1;
    };

    // ACE's saline bags (model, picture, weight) with the clear saline look
    class solar_60th_Bacta_IV: ACE_salineIV {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Bacta IV (1000ml)";
        descriptionShort = "1000 ml of bacta. Restores blood 1.5x faster than a blood or plasma IV.";
        ace_medical_isMedicalItem = 1;
    };
    class solar_60th_Bacta_IV_500: ACE_salineIV_500 {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Bacta IV (500ml)";
        descriptionShort = "500 ml of bacta. Restores blood 1.5x faster than a blood or plasma IV.";
        ace_medical_isMedicalItem = 1;
    };
    class solar_60th_Bacta_IV_250: ACE_salineIV_250 {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Bacta IV (250ml)";
        descriptionShort = "250 ml of bacta. Restores blood 1.5x faster than a blood or plasma IV.";
        ace_medical_isMedicalItem = 1;
    };
};

// ACE medical menu actions
class ace_medical_treatment_actions {
    class Morphine;
    class BloodIV;
    class BloodIV_500;
    class BloodIV_250;
    class IDA_BactaBandage;

    // ace_medical_treatment_fnc_fullHeal is ACE's full heal, the same one Zeus heal uses:
    // it resets wounds, blood, pain, fractures and vitals on every body part wherever the patient is local
    class solar_60th_BactaInjection: Morphine {
        displayName = "Inject Bacta";
        displayNameProgress = "Injecting Bacta...";
        items[] = {"solar_60th_Bacta_Injector"};
        allowedSelections[] = {"Head", "Body", "LeftArm", "RightArm", "LeftLeg", "RightLeg"};
        allowSelfTreatment = 1;
        medicRequired = 0;
        treatmentTime = 2;
        treatmentTimeTrained = 2; // Morphine's is ACE's trained autoinjector setting (5 s), which medics would get
        condition = "";
        callbackSuccess = "ace_medical_treatment_fnc_fullHeal";
    };

    // ACE looks the bandage's wound effectiveness up under Bandaging by this action's class name, so the two
    // class names below have to match
    class solar_60th_BactaBandage: IDA_BactaBandage {
        displayName = "[60th] Bacta Bandage";
        items[] = {"solar_60th_Bacta_Bandage"};
    };

    // Each size inherits the blood bag of the same size, so it keeps the same IV rules (medic level, KAT IV line,
    // time) and KAT's fluid callback scaled to that volume
    class solar_60th_BactaIV: BloodIV {
        displayName = "Give Bacta IV (1000ml)";
        displayNameProgress = "Transfusing Bacta...";
        items[] = {"solar_60th_Bacta_IV"};
    };
    class solar_60th_BactaIV_500: BloodIV_500 {
        displayName = "Give Bacta IV (500ml)";
        displayNameProgress = "Transfusing Bacta...";
        items[] = {"solar_60th_Bacta_IV_500"};
    };
    class solar_60th_BactaIV_250: BloodIV_250 {
        displayName = "Give Bacta IV (250ml)";
        displayNameProgress = "Transfusing Bacta...";
        items[] = {"solar_60th_Bacta_IV_250"};
    };
};

// Wound effectiveness and reopening: the same as IDA's Bacta Bandage (5 on every wound type)
class ace_medical_treatment {
    class Bandaging {
        class IDA_BactaBandage;
        class solar_60th_BactaBandage: IDA_BactaBandage {};
    };

    // Looked up by the action's class name. KAT replaces ACE's IV flow and ignores rateCoef: every bag runs at the
    // line's full rate at the same time. A ratio with more than one entry makes ACE split it into separate bags,
    // so a third and two thirds of the bag run side by side and it is all in after two thirds of the time (1.5x blood/plasma)
    class IV {
        class BloodIV;
        class solar_60th_BactaIV: BloodIV {
            volume = 1000;
            ratio[] = {"Blood", 0.333, "Blood", 0.667};
        };
        class solar_60th_BactaIV_500: solar_60th_BactaIV {
            volume = 500;
        };
        class solar_60th_BactaIV_250: solar_60th_BactaIV {
            volume = 250;
        };
    };
};
