// Squad Lead Panel: sections down the left, the picked section on the right. Opened with solar_60th_fnc_slPanelOpen,
// refreshed by solar_60th_fnc_slPanelUpdate. The squad rows and status lights are created on open.
//
// Clone helmet style, built from the Squad Cameras menu's pieces (HUD dialog.hpp): accent header tabs with a rule
// running off them, and solar_60th_fnc_slPanelOpen puts accent corner brackets on the window and both columns.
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

// Section button on the left
#define NAV_BUTTON(NAME,IDC,SECTION,LABEL,BY) \
    class NAME: solar_60th_hud_dlgButton { \
        idc = IDC; \
        text = LABEL; \
        onButtonClick = QUOTE(solar_60th_slPanel_section = SECTION; call solar_60th_fnc_slPanelUpdate); \
        x = QUOTE(PX(0.8)); y = QUOTE(PY(BY)); w = QUOTE(PW(6.4)); h = QUOTE(PH(1.4)); \
    }

// Airborne condition: the button sets it, its description (filled by the update) sits beside it. The light left of the
// button is made on open
#define CONDITION_ROW(NAME,IDC,TEXT_IDC,CONDITION,LABEL,BY) \
    class NAME: solar_60th_hud_dlgButton { \
        idc = IDC; \
        text = LABEL; \
        onButtonClick = QUOTE([CONDITION] call solar_60th_fnc_slPanelSetAirborne); \
        x = QUOTE(PX(10.4)); y = QUOTE(PY(BY)); w = QUOTE(PW(8)); h = QUOTE(PH(1.6)); \
    }; \
    class NAME##Text: solar_60th_hud_dlgText { \
        idc = TEXT_IDC; \
        x = QUOTE(PX(18.9)); y = QUOTE(PY(BY)); w = QUOTE(PW(12.4)); h = QUOTE(PH(1.6)); \
    }

class solar_60th_hud_dlgBox;
class solar_60th_hud_dlgTab;
class solar_60th_hud_dlgRule;
class solar_60th_hud_dlgText;
class solar_60th_hud_dlgButton;

class solar_60th_RscSlPanel {
    idd = 60680;
    movingEnable = 0;
    enableSimulation = 1;
    onLoad = "uiNamespace setVariable ['solar_60th_slPanel_display', _this select 0]";
    onUnload = "uiNamespace setVariable ['solar_60th_slPanel_display', displayNull]";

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
        class TitleAccent: solar_60th_hud_dlgBox {
            idc = 92;
            x = QUOTE(PX(0)); y = QUOTE(PY(1.6)); w = QUOTE(PW(32)); h = QUOTE(PH(0.08));
            colorBackground[] = {0.85, 0.52, 0.17, 1};
        };
        // Rules off the section tabs
        class NavRule: solar_60th_hud_dlgRule {
            idc = 94;
            x = QUOTE(PX(5.3)); y = QUOTE(PY(2.35)); w = QUOTE(PW(2.2));
        };
        class ContentRule: solar_60th_hud_dlgRule {
            idc = 95;
            x = QUOTE(PX(13.1)); y = QUOTE(PY(2.35)); w = QUOTE(PW(18.4));
        };
        class NavBg: solar_60th_hud_dlgBox {
            idc = 93;
            x = QUOTE(PX(0.5)); y = QUOTE(PY(2.8)); w = QUOTE(PW(7)); h = QUOTE(PH(14.4));
            colorBackground[] = {0, 0, 0, 0.3};
        };
        class ContentBg: solar_60th_hud_dlgBox {
            idc = 96;
            x = QUOTE(PX(8.3)); y = QUOTE(PY(2.8)); w = QUOTE(PW(23.2)); h = QUOTE(PH(14.4));
            colorBackground[] = {0, 0, 0, 0.3};
        };
    };

    class controls {
        class TitleTab: solar_60th_hud_dlgTab {
            idc = 102;
            text = "SQD-CMD";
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

        // Sections
        class NavLabel: solar_60th_hud_dlgTab {
            idc = 200;
            text = "SECTIONS";
            x = QUOTE(PX(0.5)); y = QUOTE(PY(1.9)); w = QUOTE(PW(4.5)); h = QUOTE(PH(0.9));
        };
        NAV_BUTTON(NavSquad,201,0,"SQUAD STATUS",3.2);
        NAV_BUTTON(NavAirborne,202,1,"AIRBORNE STATUS",4.9);

        // The picked section. Its tab's text is set by the update (SQD-STS / AB-COND)
        class ContentLabel: solar_60th_hud_dlgTab {
            idc = 300;
            x = QUOTE(PX(8.3)); y = QUOTE(PY(1.9)); w = QUOTE(PW(4.5)); h = QUOTE(PH(0.9));
        };

        // Squad Status: column headings. The rows are made on open
        class SquadHeadName: solar_60th_hud_dlgText {
            idc = 310;
            x = QUOTE(PX(8.6)); y = QUOTE(PY(3)); w = QUOTE(PW(9.2)); h = QUOTE(PH(1));
        };
        class SquadHeadAmmo: SquadHeadName {
            idc = 311;
            x = QUOTE(PX(18)); w = QUOTE(PW(4.3));
        };
        class SquadHeadLauncher: SquadHeadName {
            idc = 312;
            x = QUOTE(PX(22.5)); w = QUOTE(PW(4.3));
        };
        class SquadHeadMedical: SquadHeadName {
            idc = 313;
            x = QUOTE(PX(27)); w = QUOTE(PW(4.3));
        };
        class SquadHeadRule: solar_60th_hud_dlgRule {
            idc = 314;
            x = QUOTE(PX(8.6)); y = QUOTE(PY(4.05)); w = QUOTE(PW(22.6));
        };

        // Airborne Status
        CONDITION_ROW(ConditionGreen,400,430,0,"CONDITION GREEN",3.4);
        CONDITION_ROW(ConditionYellow,401,431,1,"CONDITION YELLOW",6.4);
        CONDITION_ROW(ConditionRed,402,432,2,"CONDITION RED",9.4);
        CONDITION_ROW(ConditionBlack,403,433,3,"CONDITION BLACK",12.4);
        class AirborneCurrent: solar_60th_hud_dlgText {
            idc = 440;
            x = QUOTE(PX(8.6)); y = QUOTE(PY(15.6)); w = QUOTE(PW(22.6)); h = QUOTE(PH(1.2));
        };

        class Close: solar_60th_hud_dlgButton {
            idc = 500;
            text = "CLOSE";
            onButtonClick = "(ctrlParent (_this select 0)) closeDisplay 1";
            x = QUOTE(PX(27.7)); y = QUOTE(PY(17.5)); w = QUOTE(PW(3.8)); h = QUOTE(PH(1.1));
        };
        class Hint: solar_60th_hud_dlgText {
            idc = 510;
            x = QUOTE(PX(0.5)); y = QUOTE(PY(18.9)); w = QUOTE(PW(31)); h = QUOTE(PH(0.9));
        };
    };
};
