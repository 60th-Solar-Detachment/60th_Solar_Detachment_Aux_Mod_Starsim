// Squad Cameras menu: squad list on the left, a live preview of the picked squad member's helmet cam on the right,
// view mode buttons and Feed Off underneath. Opened with solar_60th_fnc_hudCamOpen, refreshed by solar_60th_fnc_hudCamDialog.
// Close it and the picked feed stays in the bottom right of the HUD.
//
// Clone helmet style: accent header tabs with a rule running off them, and solar_60th_fnc_hudCamOpen puts accent
// corner brackets on the window, the squad list and the feed.
//
// Laid out on the standard 40 x 25 GUI grid, using a 32 x 20 block in the middle of it.

#define QUOTE(P1) #P1
#define GW (((safeZoneW / safeZoneH) min 1.2) / 40)
#define GH ((((safeZoneW / safeZoneH) min 1.2) / 1.2) / 25)
#define GX (safeZoneX + (safeZoneW - ((safeZoneW / safeZoneH) min 1.2)) / 2)
#define GY (safeZoneY + (safeZoneH - (((safeZoneW / safeZoneH) min 1.2) / 1.2)) / 2)
#define PX(N) ((N + 4) * GW + GX)
#define PY(N) ((N + 2.5) * GH + GY)
#define PW(N) ((N) * GW)
#define PH(N) ((N) * GH)

#define MODE_BUTTON(NAME,IDC,MODE,LABEL,BX) \
    class NAME: solar_60th_hud_dlgButton { \
        idc = IDC; \
        text = LABEL; \
        onButtonClick = QUOTE(solar_60th_hud_camViewMode = MODE; solar_60th_hud_nextUpdate = 0; solar_60th_hud_camDialogNext = 0); \
        x = QUOTE(PX(BX)); y = QUOTE(PY(17.4)); w = QUOTE(PW(3.8)); h = QUOTE(PH(1.1)); \
    }

class RscListBox;
class RscButton;

class solar_60th_hud_dlgBox: RscText {
    idc = -1;
    x = 0; y = 0; w = 0; h = 0;
    text = "";
    colorBackground[] = {0, 0, 0, 0};
};
// Section header tab: solid accent block, dark letters
class solar_60th_hud_dlgTab: RscText {
    idc = -1;
    style = 2;
    font = "PuristaBold";
    sizeEx = QUOTE(PH(0.75));
    colorText[] = {0.08, 0.08, 0.08, 1};
    colorBackground[] = {0.85, 0.52, 0.17, 0.9};
    shadow = 0;
};
// Rule running off a section tab
class solar_60th_hud_dlgRule: RscText {
    idc = -1;
    text = "";
    h = "pixelH";
    colorBackground[] = {0.85, 0.52, 0.17, 0.45};
};
class solar_60th_hud_dlgText: RscStructuredText {
    idc = -1;
    size = QUOTE(PH(0.9));
    colorBackground[] = {0, 0, 0, 0};
    class Attributes {
        font = "PuristaMedium";
        color = "#dddddd";
        align = "left";
        valign = "middle";
        shadow = 1;
    };
};
class solar_60th_hud_dlgButton: RscButton {
    idc = -1;
    font = "PuristaBold";
    sizeEx = QUOTE(PH(0.8));
    shadow = 0;
    colorText[] = {0.87, 0.87, 0.87, 1};
    colorDisabled[] = {0.87, 0.87, 0.87, 0.4};
    colorBackground[] = {0.85, 0.52, 0.17, 0.2};
    colorBackgroundActive[] = {0.85, 0.52, 0.17, 0.6};
    colorBackgroundDisabled[] = {0.2, 0.2, 0.2, 0.4};
    colorFocused[] = {0.85, 0.52, 0.17, 0.35};
    colorShadow[] = {0, 0, 0, 0};
    colorBorder[] = {0, 0, 0, 0};
    offsetPressedX = 0;
    offsetPressedY = 0;
};

class solar_60th_RscHudCamDialog {
    idd = 60670;
    movingEnable = 0;
    enableSimulation = 1;
    onLoad = "uiNamespace setVariable ['solar_60th_hud_camDialog', _this select 0]";
    onUnload = "uiNamespace setVariable ['solar_60th_hud_camDialog', displayNull]";

    class controlsBackground {
        class Background: solar_60th_hud_dlgBox {
            idc = 90;
            x = QUOTE(PX(0)); y = QUOTE(PY(0)); w = QUOTE(PW(32)); h = QUOTE(PH(20));
            colorBackground[] = {0.08, 0.08, 0.08, 0.92};
        };
        class TitleBand: solar_60th_hud_dlgBox {
            idc = 91;
            x = QUOTE(PX(0)); y = QUOTE(PY(0)); w = QUOTE(PW(32)); h = QUOTE(PH(1.6));
            colorBackground[] = {0.85, 0.52, 0.17, 0.08};
        };
        // Rules off the section tabs
        class SquadRule: solar_60th_hud_dlgRule {
            idc = 94;
            x = QUOTE(PX(4.8)); y = QUOTE(PY(2.35)); w = QUOTE(PW(4.7));
        };
        class PreviewRule: solar_60th_hud_dlgRule {
            idc = 95;
            x = QUOTE(PX(14.8)); y = QUOTE(PY(2.35)); w = QUOTE(PW(16.7));
        };
        class TitleAccent: solar_60th_hud_dlgBox {
            idc = 92;
            x = QUOTE(PX(0)); y = QUOTE(PY(1.6)); w = QUOTE(PW(32)); h = QUOTE(PH(0.08));
            colorBackground[] = {0.85, 0.52, 0.17, 1};
        };
        class PreviewBg: solar_60th_hud_dlgBox {
            idc = 93;
            x = QUOTE(PX(10)); y = QUOTE(PY(2.8)); w = QUOTE(PW(21.5)); h = QUOTE(PH(14.2));
            colorBackground[] = {0, 0, 0, 0.6};
        };
    };

    class controls {
        class TitleTab: solar_60th_hud_dlgTab {
            idc = 102;
            text = "HLM-CAM";
            x = QUOTE(PX(0.5)); y = QUOTE(PY(0.3)); w = QUOTE(PW(4)); h = QUOTE(PH(1));
            sizeEx = QUOTE(PH(0.85));
        };
        class Title: solar_60th_hud_dlgText {
            idc = 100;
            x = QUOTE(PX(4.9)); y = QUOTE(PY(0.1)); w = QUOTE(PW(15.6)); h = QUOTE(PH(1.4));
        };
        class TitleRight: solar_60th_hud_dlgText {
            idc = 101;
            x = QUOTE(PX(16)); y = QUOTE(PY(0.1)); w = QUOTE(PW(15.5)); h = QUOTE(PH(1.4));
        };

        class SquadLabel: solar_60th_hud_dlgTab {
            idc = 200;
            text = "SQD-NET";
            x = QUOTE(PX(0.5)); y = QUOTE(PY(1.9)); w = QUOTE(PW(4)); h = QUOTE(PH(0.9));
        };
        class SquadList: RscListBox {
            idc = 201;
            x = QUOTE(PX(0.5)); y = QUOTE(PY(2.8)); w = QUOTE(PW(9)); h = QUOTE(PH(15.7));
            font = "RobotoCondensed";
            sizeEx = QUOTE(PH(0.9));
            rowHeight = QUOTE(PH(1.3));
            shadow = 0;
            colorBackground[] = {0, 0, 0, 0.3};
            colorSelectBackground[] = {0.85, 0.52, 0.17, 0.3};
            colorSelectBackground2[] = {0.85, 0.52, 0.17, 0.3};
            onLBSelChanged = "params ['_ctrl', '_index']; if (_index >= 0) then {solar_60th_hud_camTarget = solar_60th_hud_camMembers select (_ctrl lbValue _index); solar_60th_hud_nextUpdate = 0; solar_60th_hud_camDialogNext = 0}";
        };

        class PreviewLabel: solar_60th_hud_dlgTab {
            idc = 300;
            text = "LIVE FEED";
            x = QUOTE(PX(10)); y = QUOTE(PY(1.9)); w = QUOTE(PW(4.5)); h = QUOTE(PH(0.9));
        };
        // Resized to 2:1 on open so the feed isn't stretched
        class Preview: RscPicture {
            idc = 301;
            text = "#(argb,1024,512,1)r2t(solar60hudcam,1.0)";
            x = QUOTE(PX(10)); y = QUOTE(PY(2.8)); w = QUOTE(PW(21.5)); h = QUOTE(PH(14.2));
        };
        class PreviewTitle: solar_60th_hud_dlgText {
            idc = 302;
            x = QUOTE(PX(10.3)); y = QUOTE(PY(2.9)); w = QUOTE(PW(20.9)); h = QUOTE(PH(1.1));
        };
        class PreviewStatus: solar_60th_hud_dlgText {
            idc = 303;
            x = QUOTE(PX(10)); y = QUOTE(PY(9)); w = QUOTE(PW(21.5)); h = QUOTE(PH(2));
        };

        MODE_BUTTON(ModeNormal,400,0,"NORMAL",10);
        MODE_BUTTON(ModeNight,401,1,"NIGHT",14);
        MODE_BUTTON(ModeThermal,402,2,"THERMAL",18);
        class FeedOff: solar_60th_hud_dlgButton {
            idc = 410;
            text = "FEED OFF";
            onButtonClick = "solar_60th_hud_camTarget = objNull; solar_60th_hud_camTargetUID = ''; solar_60th_hud_nextUpdate = 0; solar_60th_hud_camDialogNext = 0";
            x = QUOTE(PX(23.5)); y = QUOTE(PY(17.4)); w = QUOTE(PW(3.8)); h = QUOTE(PH(1.1));
        };
        class Close: solar_60th_hud_dlgButton {
            idc = 411;
            text = "CLOSE";
            onButtonClick = "(ctrlParent (_this select 0)) closeDisplay 1";
            x = QUOTE(PX(27.7)); y = QUOTE(PY(17.4)); w = QUOTE(PW(3.8)); h = QUOTE(PH(1.1));
        };

        class Hint: solar_60th_hud_dlgText {
            idc = 500;
            x = QUOTE(PX(0.5)); y = QUOTE(PY(18.9)); w = QUOTE(PW(31)); h = QUOTE(PH(0.9));
        };
    };
};
