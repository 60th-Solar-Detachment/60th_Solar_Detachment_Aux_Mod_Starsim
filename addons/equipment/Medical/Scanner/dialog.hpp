// Med Scanner interface (doctors only): squad list, patient header, ACE's body image, vitals tiles, full condition
// scan, ACE's per-body-part injury list (with KAT's additions) and the treatment log. Opened with
// solar_60th_fnc_medScannerOpen, refreshed by solar_60th_fnc_medScannerDialog.
//
// Clone helmet style: every section has an accent header tab with a rule running off it, and
// solar_60th_fnc_medScannerOpen puts accent corner brackets on the window, lists, body and tiles.
//
// Laid out on the standard 40 x 25 GUI grid, the same one ACE's medical menu uses, so ACE's body image fits as is.

#define QUOTE(P1) #P1
#define GW (((safeZoneW / safeZoneH) min 1.2) / 40)
#define GH ((((safeZoneW / safeZoneH) min 1.2) / 1.2) / 25)
#define GX (safeZoneX + (safeZoneW - ((safeZoneW / safeZoneH) min 1.2)) / 2)
#define GY (safeZoneY + (safeZoneH - (((safeZoneW / safeZoneH) min 1.2) / 1.2)) / 2)
#define PX(N) ((N) * GW + GX)
#define PY(N) ((N) * GH + GY)
#define PW(N) ((N) * GW)
#define PH(N) ((N) * GH)

// Where ACE's body image sits. The click areas below are ACE's, moved with it
#define BODY_X 11.5
#define BODY_Y 3.9

// Vitals tile: background, label and value
#define TILE(NAME,IDC_BG,IDC_LABEL,IDC_VALUE,TX,TY) \
    class NAME##Bg: solar_60th_medScanner_dlgBox { \
        idc = IDC_BG; \
        x = QUOTE(PX(TX)); y = QUOTE(PY(TY)); w = QUOTE(PW(4)); h = QUOTE(PH(3.5)); \
        colorBackground[] = {1, 1, 1, 0.05}; \
    }; \
    class NAME##Label: solar_60th_medScanner_dlgLabel { \
        idc = IDC_LABEL; \
        x = QUOTE(PX(TX + 0.2)); y = QUOTE(PY(TY + 0.15)); w = QUOTE(PW(3.6)); h = QUOTE(PH(0.9)); \
        sizeEx = QUOTE(PH(0.7)); \
    }; \
    class NAME##Value: solar_60th_medScanner_dlgText { \
        idc = IDC_VALUE; \
        x = QUOTE(PX(TX + 0.1)); y = QUOTE(PY(TY + 1.1)); w = QUOTE(PW(3.8)); h = QUOTE(PH(2.2)); \
    }

// Transparent click area over a body part
#define BODY_BUTTON(NAME,PART,TIP,BX,BY,BW,BH) \
    class NAME: solar_60th_medScanner_dlgBodyButton { \
        onButtonClick = QUOTE(solar_60th_medScanner_bodyPart = PART; solar_60th_medScanner_dialogNext = 0); \
        tooltip = TIP; \
        x = QUOTE(PX(BODY_X + BX)); y = QUOTE(PY(BODY_Y + BY)); w = QUOTE(PW(BW)); h = QUOTE(PH(BH)); \
    }

class RscListBox;
class RscButton;
class ace_medical_gui_BodyImage;

class solar_60th_medScanner_dlgBox: RscText {
    idc = -1;
    x = 0; y = 0; w = 0; h = 0;
    text = "";
    colorBackground[] = {0, 0, 0, 0};
};
class solar_60th_medScanner_dlgLabel: RscText {
    idc = -1;
    font = "PuristaMedium";
    sizeEx = QUOTE(PH(0.75));
    colorText[] = {0.95, 0.72, 0.45, 1};
    colorBackground[] = {0, 0, 0, 0};
    shadow = 0;
};
// Section header tab: solid accent block, dark letters
class solar_60th_medScanner_dlgTab: RscText {
    idc = -1;
    style = 2;
    font = "PuristaBold";
    sizeEx = QUOTE(PH(0.75));
    colorText[] = {0.08, 0.08, 0.08, 1};
    colorBackground[] = {0.85, 0.52, 0.17, 0.9};
    shadow = 0;
};
// Rule running off a section tab
class solar_60th_medScanner_dlgRule: RscText {
    idc = -1;
    text = "";
    h = "pixelH";
    colorBackground[] = {0.85, 0.52, 0.17, 0.45};
};
class solar_60th_medScanner_dlgText: RscStructuredText {
    idc = -1;
    size = QUOTE(PH(0.9));
    colorBackground[] = {0, 0, 0, 0};
    class Attributes {
        font = "PuristaMedium";
        color = "#ffffff";
        align = "left";
        valign = "middle";
        shadow = 0;
    };
};
class solar_60th_medScanner_dlgList: RscListBox {
    idc = -1;
    font = "RobotoCondensed";
    sizeEx = QUOTE(PH(0.8));
    rowHeight = QUOTE(PH(0.95));
    colorBackground[] = {0, 0, 0, 0.3};
    colorText[] = {1, 1, 1, 1};
    colorSelect[] = {1, 1, 1, 1};
    colorSelect2[] = {1, 1, 1, 1};
    colorSelectBackground[] = {0.85, 0.52, 0.17, 0.3};
    colorSelectBackground2[] = {0.85, 0.52, 0.17, 0.3};
    colorSelectRight[] = {1, 1, 1, 1};
    colorSelect2Right[] = {1, 1, 1, 1};
    shadow = 0;
};
class solar_60th_medScanner_dlgBodyButton: RscButton {
    idc = -1;
    text = "";
    colorBackground[] = {0, 0, 0, 0};
    colorBackgroundActive[] = {0, 0, 0, 0};
    colorBackgroundDisabled[] = {0, 0, 0, 0};
    colorFocused[] = {0, 0, 0, 0};
    colorShadow[] = {0, 0, 0, 0};
    colorBorder[] = {0, 0, 0, 0};
};

class solar_60th_RscMedScannerDialog {
    idd = 60660;
    movingEnable = 0;
    enableSimulation = 1;
    onLoad = "uiNamespace setVariable ['solar_60th_medScanner_dialog', _this select 0]";
    onUnload = "uiNamespace setVariable ['solar_60th_medScanner_dialog', displayNull]";

    class controlsBackground {
        class Background: solar_60th_medScanner_dlgBox {
            idc = 90;
            x = QUOTE(PX(0)); y = QUOTE(PY(0)); w = QUOTE(PW(40)); h = QUOTE(PH(25));
            colorBackground[] = {0.08, 0.08, 0.08, 0.92};
        };
        class TitleBand: solar_60th_medScanner_dlgBox {
            idc = 91;
            x = QUOTE(PX(0)); y = QUOTE(PY(0)); w = QUOTE(PW(40)); h = QUOTE(PH(1.6));
            colorBackground[] = {0.85, 0.52, 0.17, 0.08};
        };
        // Rules off the section tabs
        class SquadRule: solar_60th_medScanner_dlgRule {
            idc = 95;
            x = QUOTE(PX(4.8)); y = QUOTE(PY(2.35)); w = QUOTE(PW(6.2));
        };
        class ConditionsRule: solar_60th_medScanner_dlgRule {
            idc = 96;
            x = QUOTE(PX(29.13)); y = QUOTE(PY(2.35)); w = QUOTE(PW(10.37));
        };
        class PartRule: solar_60th_medScanner_dlgRule {
            idc = 97;
            x = QUOTE(PX(34.63)); y = QUOTE(PY(14.75)); w = QUOTE(PW(4.87));
        };
        class LogRule: solar_60th_medScanner_dlgRule {
            idc = 98;
            x = QUOTE(PX(30.63)); y = QUOTE(PY(20.85)); w = QUOTE(PW(8.87));
        };
        class TitleAccent: solar_60th_medScanner_dlgBox {
            idc = 92;
            x = QUOTE(PX(0)); y = QUOTE(PY(1.6)); w = QUOTE(PW(40)); h = QUOTE(PH(0.08));
            colorBackground[] = {0.85, 0.52, 0.17, 1};
        };
        class PatientBand: solar_60th_medScanner_dlgBox {
            idc = 93;
            x = QUOTE(PX(11.5)); y = QUOTE(PY(1.9)); w = QUOTE(PW(12.33)); h = QUOTE(PH(1.9));
            colorBackground[] = {1, 1, 1, 0.05};
        };
        class PatientStrip: solar_60th_medScanner_dlgBox {
            idc = 94;
            x = QUOTE(PX(11.5)); y = QUOTE(PY(1.9)); w = QUOTE(PW(0.12)); h = QUOTE(PH(1.9));
            colorBackground[] = {0.35, 0.85, 0.35, 1};
        };
    };

    class controls {
        // Title bar
        class LiveDot: solar_60th_medScanner_dlgBox {
            idc = 100;
            x = QUOTE(PX(0.5)); y = QUOTE(PY(0.55)); w = QUOTE(PW(0.4)); h = QUOTE(PH(0.5));
            colorBackground[] = {0.35, 0.85, 0.35, 1};
        };
        class TitleTab: solar_60th_medScanner_dlgTab {
            idc = 103;
            text = "MED-ADV";
            x = QUOTE(PX(1.2)); y = QUOTE(PY(0.3)); w = QUOTE(PW(4)); h = QUOTE(PH(1));
            sizeEx = QUOTE(PH(0.85));
        };
        class Title: solar_60th_medScanner_dlgText {
            idc = 101;
            x = QUOTE(PX(5.6)); y = QUOTE(PY(0.1)); w = QUOTE(PW(17)); h = QUOTE(PH(1.4));
        };
        class TitleRight: solar_60th_medScanner_dlgText {
            idc = 102;
            x = QUOTE(PX(20)); y = QUOTE(PY(0.1)); w = QUOTE(PW(19.5)); h = QUOTE(PH(1.4));
        };

        // Squad
        class SquadLabel: solar_60th_medScanner_dlgTab {
            idc = 200;
            text = "SQD-NET";
            x = QUOTE(PX(0.5)); y = QUOTE(PY(1.9)); w = QUOTE(PW(4)); h = QUOTE(PH(0.9));
        };
        class SquadList: solar_60th_medScanner_dlgList {
            idc = 201;
            x = QUOTE(PX(0.5)); y = QUOTE(PY(2.8)); w = QUOTE(PW(10.5)); h = QUOTE(PH(21.6));
            sizeEx = QUOTE(PH(0.9));
            rowHeight = QUOTE(PH(1.3));
            onLBSelChanged = "params ['_ctrl', '_index']; if (_index >= 0) then {solar_60th_medScanner_target = (solar_60th_medScanner_dialogMembers select (_ctrl lbValue _index)) select 1; solar_60th_medScanner_dialogNext = 0}";
        };

        // Patient
        class PatientName: solar_60th_medScanner_dlgText {
            idc = 300;
            x = QUOTE(PX(11.8)); y = QUOTE(PY(1.9)); w = QUOTE(PW(11.9)); h = QUOTE(PH(1.1));
        };
        class PatientInfo: solar_60th_medScanner_dlgText {
            idc = 301;
            x = QUOTE(PX(11.8)); y = QUOTE(PY(2.85)); w = QUOTE(PW(11.9)); h = QUOTE(PH(0.9));
        };
        class BodyImage: ace_medical_gui_BodyImage {
            x = QUOTE(PX(BODY_X));
            y = QUOTE(PY(BODY_Y));
        };
        BODY_BUTTON(SelectHead,0,"Head",5.47,0.47,1.4,1.8);
        BODY_BUTTON(SelectTorso,1,"Torso",5.07,2.27,2.2,3.8);
        BODY_BUTTON(SelectArmLeft,2,"Left Arm",7.27,2.37,1.1,4.6);
        BODY_BUTTON(SelectArmRight,3,"Right Arm",3.97,2.37,1.1,4.6);
        BODY_BUTTON(SelectLegLeft,4,"Left Leg",6.17,6.07,1.1,5.8);
        BODY_BUTTON(SelectLegRight,5,"Right Leg",5.07,6.07,1.1,5.8);
        class BodyHint: solar_60th_medScanner_dlgText {
            idc = 310;
            x = QUOTE(PX(11.5)); y = QUOTE(PY(16.3)); w = QUOTE(PW(12.33)); h = QUOTE(PH(0.8));
        };

        // Vitals tiles, 3 x 2
        TILE(TileHR,400,410,420,11.5,17.2);
        TILE(TileBP,401,411,421,15.665,17.2);
        TILE(TileSpO2,402,412,422,19.83,17.2);
        TILE(TileResp,403,413,423,11.5,20.9);
        TILE(TileTemp,404,414,424,15.665,20.9);
        TILE(TileBlood,405,415,425,19.83,20.9);

        // Conditions, body part and log
        class ConditionsLabel: solar_60th_medScanner_dlgTab {
            idc = 500;
            text = "FULL SCAN";
            x = QUOTE(PX(24.33)); y = QUOTE(PY(1.9)); w = QUOTE(PW(4.5)); h = QUOTE(PH(0.9));
        };
        class ConditionsList: solar_60th_medScanner_dlgList {
            idc = 501;
            x = QUOTE(PX(24.33)); y = QUOTE(PY(2.8)); w = QUOTE(PW(15.17)); h = QUOTE(PH(11.3));
        };
        class PartLabel: solar_60th_medScanner_dlgTab {
            idc = 510;
            x = QUOTE(PX(24.33)); y = QUOTE(PY(14.3)); w = QUOTE(PW(10)); h = QUOTE(PH(0.9));
        };
        class PartList: solar_60th_medScanner_dlgList {
            idc = 511;
            x = QUOTE(PX(24.33)); y = QUOTE(PY(15.2)); w = QUOTE(PW(15.17)); h = QUOTE(PH(5));
        };
        class LogLabel: solar_60th_medScanner_dlgTab {
            idc = 520;
            text = "TREATMENT LOG";
            x = QUOTE(PX(24.33)); y = QUOTE(PY(20.4)); w = QUOTE(PW(6)); h = QUOTE(PH(0.9));
        };
        class LogList: solar_60th_medScanner_dlgList {
            idc = 521;
            x = QUOTE(PX(24.33)); y = QUOTE(PY(21.3)); w = QUOTE(PW(15.17)); h = QUOTE(PH(3.1));
            sizeEx = QUOTE(PH(0.7));
            rowHeight = QUOTE(PH(0.8));
        };

        class Hint: solar_60th_medScanner_dlgText {
            idc = 600;
            x = QUOTE(PX(0.5)); y = QUOTE(PY(24.45)); w = QUOTE(PW(39)); h = QUOTE(PH(0.55));
        };
    };
};
