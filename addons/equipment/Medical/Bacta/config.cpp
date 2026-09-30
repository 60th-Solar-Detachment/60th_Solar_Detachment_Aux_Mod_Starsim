class CfgPatches {
    class solar_60th_equipment_Bacta {
        units[] = {};
        weapons[] = {"solar_60th_Bacta_Injector"};
        requiredVersion = 2.02;
        requiredAddons[] = {"ace_medical_treatment"};
    };
};

class CfgWeapons {
    // ACE
    class ACE_morphine;

    class solar_60th_Bacta_Injector: ACE_morphine {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Bacta Injector";
        descriptionShort = "Fully heals the patient. Takes 2 seconds to inject.";
        ace_medical_isMedicalItem = 1;
    };
};

// ACE medical menu action. ace_medical_treatment_fnc_fullHeal is ACE's full heal, the same one Zeus heal uses:
// it resets wounds, blood, pain, fractures and vitals on every body part wherever the patient is local
class ace_medical_treatment_actions {
    class Morphine;
    class solar_60th_BactaInjection: Morphine {
        displayName = "Inject Bacta";
        displayNameProgress = "Injecting Bacta...";
        items[] = {"solar_60th_Bacta_Injector"};
        allowedSelections[] = {"Head", "Body", "LeftArm", "RightArm", "LeftLeg", "RightLeg"};
        allowSelfTreatment = 1;
        medicRequired = 0;
        treatmentTime = 2;
        condition = "";
        callbackSuccess = "ace_medical_treatment_fnc_fullHeal";
    };
};
