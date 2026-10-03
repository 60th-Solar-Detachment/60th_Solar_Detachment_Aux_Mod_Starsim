class CfgPatches {
    class solar_60th_weapons_Knife {
        units[] = {};
        weapons[] = {"solar_60th_Clone_Knife", "solar_60th_VibroKnife"};
        requiredVersion = 2.0;
        requiredAddons[] = {"IDA_Melee"};
    };
};

class CfgWeapons {
    // IDA (IMS knives, sidearm slot)
    class IDA_Clone_Knife;
    class IDA_VibroKnife;

    // IMS's Rotate ability swaps to the reversed grip. Point it at ours so the knife stays a 60th one.
    // The reversed grips copy IDA's reversed model, picture and execution from IDA_*_Knife_Reversed
    class solar_60th_Clone_Knife: IDA_Clone_Knife {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_Clone_Knife";
        displayName = "[60th] Clone Knife";
        IMS_WeaponEventHandler_Special = "[player, 'solar_60th_Clone_Knife_reversed'] spawn WBK_IMS_WeaponAbility_Rotate;";
    };
    class solar_60th_Clone_Knife_reversed: solar_60th_Clone_Knife {
        scope = 1;
        model = "Indecisive_Armoury_Melee\Data\Clone_Knife\Models\IDA_Clone_Knife_Reversed.p3d";
        picture = "\Indecisive_Armoury_Melee\Data\CloneKnifeReverse_ui.paa";
        IMS_ExecutionType = "ReversedKnife";
        scopeArsenal = 0;
        baseWeapon = "solar_60th_Clone_Knife_reversed";
        displayName = "[60th] Clone Knife (Reversed)";
        IMS_WeaponEventHandler_Special = "[player, 'solar_60th_Clone_Knife'] spawn WBK_IMS_WeaponAbility_Rotate;";
    };

    class solar_60th_VibroKnife: IDA_VibroKnife {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_VibroKnife";
        displayName = "[60th] Vibro Knife";
        IMS_WeaponEventHandler_Special = "[player, 'solar_60th_VibroKnife_reversed'] spawn WBK_IMS_WeaponAbility_Rotate;";
    };
    class solar_60th_VibroKnife_reversed: solar_60th_VibroKnife {
        scope = 1;
        model = "Indecisive_Armoury_Melee\Data\VibroKnife\Models\IDA_VibroKnife_Reversed.p3d";
        picture = "\Indecisive_Armoury_Melee\Data\CloneKnifeReverse_ui.paa";
        IMS_ExecutionType = "ReversedKnife";
        scopeArsenal = 0;
        baseWeapon = "solar_60th_VibroKnife_reversed";
        displayName = "[60th] Vibro Knife (Reversed)";
        IMS_WeaponEventHandler_Special = "[player, 'solar_60th_VibroKnife'] spawn WBK_IMS_WeaponAbility_Rotate;";
    };
};
