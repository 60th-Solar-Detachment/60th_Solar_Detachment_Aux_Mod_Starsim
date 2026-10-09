class CfgPatches {
    class solar_60th_equipment_JetpackFuel {
        units[] = {};
        weapons[] = {"solar_60th_Jetpack_Fuel"};
        requiredVersion = 2.16;
        requiredAddons[] = {"jen_jetpacks_core", "jen_jetpacks_example"};
    };
};

class CfgWeapons {
    // Jenna's Jetpacks
    class jen_jetpacks_core_refuelItemBase;
    class CBA_MiscItem_ItemInfo;

    // jen_jetpacks_core_isFuelCan = 1 is inherited from Jenna's base item, which is what her refuel action looks for
    class solar_60th_Jetpack_Fuel: jen_jetpacks_core_refuelItemBase {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] Jetpack Fuel Container";
        descriptionShort = "Refuels a jetpack. Use from ACE self-interaction.";
        model = "\A3\Structures_F\Items\Vessels\CanisterFuel_F.p3d";
        hiddenSelections[] = {"camo"};
        hiddenSelectionsTextures[] = {"a3\structures_f\items\vessels\data\canisterfuel_co.paa"};
        picture = "\z\jen_jetpacks\addons\example\tex\fuelcan\preview_co.paa";
        jen_jetpacks_core_fuelCanSize = 300; // one can fills any pack (Billeted and Dawn hold 300, Cadet 200). Jenna reads fuelCanAmount, not fuelCanSize
        jen_jetpacks_core_fuelCanAmount = 300; // one can fills any pack (Billeted and Dawn hold 300, Cadet 200). Jenna reads fuelCanAmount, not fuelCanSize
        class ItemInfo: CBA_MiscItem_ItemInfo {
            mass = 10; // 1 lb (mass is in 0.1 lb units)
        };
    };
};
