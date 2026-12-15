class CfgPatches {
    class solar_60th_equipment_UI {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        requiredAddons[] = {"cba_main", "ls_common"}; // ls_common: Aurebesh font (ls_aurebesh)
    };
};

// Shared UI pieces for the HUD, scanner, detector, SL panel and cam menu
class CfgFunctions {
    class solar_60th {
        class ui {
            file = "\z\solar_60th\addons\equipment\UI\functions";
            class uiHex {};
            class uiRGBA {};
            class uiEscape {};
            class uiKeyName {};
            class uiSetText {};
            class uiSetBox {};
            class uiSetPicture {};
            class uiHide {};
            class uiBrackets {};
            class uiScan {};
            class uiPanel {};
            class uiTab {};
            class uiFooter {};
        };
    };
};
