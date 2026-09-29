class CfgPatches {
    class solar_60th_equipment_TwoPrimaryWeapons {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"cba_main", "ace_arsenal", "A3_Data_F", "A3_Weapons_F", "A3_Characters_F"};
    };
};

// Two primary weapons: carry a second primary on your body and swap to it with a keybind (default 4).
// Keybind and settings are under Configure Addons > 60th Solar Detachment.
class CfgFunctions {
    class solar_60th_twoPrimary {
        class functions {
            file = "\z\solar_60th\addons\equipment\TwoPrimaryWeapons\functions";
            class addCBAKeybinds {};
            class addSettings {};
            class addEventHandlers {};
            class switchPrimaryHandler {};
            class updateShownWeapon {};
            class addSecondWeapon {};
            class validateWeapons {};
        };
    };
};

class Extended_PreInit_EventHandlers {
    class solar_60th_twoPrimary_preInit {
        init = "call compileScript ['\z\solar_60th\addons\equipment\TwoPrimaryWeapons\XEH_preInit.sqf']";
    };
};
class Extended_PostInit_EventHandlers {
    class solar_60th_twoPrimary_postInit {
        init = "call compileScript ['\z\solar_60th\addons\equipment\TwoPrimaryWeapons\XEH_postInit.sqf']";
    };
};

class CfgVehicles {
    class CargoNet_01_box_F;

    // Invisible holder the stowed weapon is attached to
    class solar_60th_twoPrimary_GWH: CargoNet_01_box_F {
        scope = 1;
        model = "\A3\Weapons_f\DummyWeapon_Single.p3d";
        showWeaponCargo = 1;
    };
};
