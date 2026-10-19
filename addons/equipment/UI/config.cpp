class CfgPatches {
    class solar_60th_equipment_UI {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        requiredAddons[] = {"cba_main", "ls_common"}; // ls_common: Aurebesh font (ls_aurebesh)
    };
};

// Shared building blocks for every 60th interface, clone helmet style: the HUD, Med Scanner, Mine Detector,
// Squad Lead Panel and Squad Cameras menu all draw their text, boxes, panels, header tabs, corner brackets, scan
// lines and footers with these, so a style change or fix happens in one place.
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
