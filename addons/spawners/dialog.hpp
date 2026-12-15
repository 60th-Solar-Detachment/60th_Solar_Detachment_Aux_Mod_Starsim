// Vehicle spawner menu. List on the left, preview + stats on the right, buttons and status line underneath.
// Same style as the squad cameras menu (equipment\HUD\dialog.hpp)

#define QUOTE(P1) #P1
#define GW (((safeZoneW / safeZoneH) min 1.2) / 40)
#define GH ((((safeZoneW / safeZoneH) min 1.2) / 1.2) / 25)
#define GX (safeZoneX + (safeZoneW - ((safeZoneW / safeZoneH) min 1.2)) / 2)
#define GY (safeZoneY + (safeZoneH - (((safeZoneW / safeZoneH) min 1.2) / 1.2)) / 2)
#define PX(N) ((N + 4) * GW + GX)
#define PY(N) ((N + 2.5) * GH + GY)
#define PW(N) ((N) * GW)
#define PH(N) ((N) * GH)

class solar_60th_RscSpawnerDialog {
    idd = 60680;
    movingEnable = 0;
    enableSimulation = 1;
    onLoad = "uiNamespace setVariable ['solar_60th_spawner_dialog', _this select 0]";
    onUnload = "uiNamespace setVariable ['solar_60th_spawner_dialog', displayNull]";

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
        class ListRule: solar_60th_hud_dlgRule {
            idc = 94;
            x = QUOTE(PX(4.8)); y = QUOTE(PY(2.35)); w = QUOTE(PW(6.7));
        };
        class PreviewRule: solar_60th_hud_dlgRule {
            idc = 95;
            x = QUOTE(PX(16.8)); y = QUOTE(PY(2.35)); w = QUOTE(PW(14.7));
        };
        class PreviewBg: solar_60th_hud_dlgBox {
            idc = 93;
            x = QUOTE(PX(12)); y = QUOTE(PY(2.8)); w = QUOTE(PW(19.5)); h = QUOTE(PH(8.2));
            colorBackground[] = {0, 0, 0, 0.6};
        };
    };

    class controls {
        class TitleTab: solar_60th_hud_dlgTab {
            idc = 102;
            text = "VHL-DEP";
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

        class ListLabel: solar_60th_hud_dlgTab {
            idc = 200;
            text = "VHL-LST";
            x = QUOTE(PX(0.5)); y = QUOTE(PY(1.9)); w = QUOTE(PW(4)); h = QUOTE(PH(0.9));
        };
        class VehicleList: RscListBox {
            idc = 201;
            x = QUOTE(PX(0.5)); y = QUOTE(PY(2.8)); w = QUOTE(PW(11)); h = QUOTE(PH(15.7));
            font = "RobotoCondensed";
            sizeEx = QUOTE(PH(0.9));
            rowHeight = QUOTE(PH(1.3));
            shadow = 0;
            colorBackground[] = {0, 0, 0, 0.3};
            colorSelectBackground[] = {0.85, 0.52, 0.17, 0.3};
            colorSelectBackground2[] = {0.85, 0.52, 0.17, 0.3};
            onLBSelChanged = "_this call solar_60th_fnc_spawnerSelect";
            onLBDblClick = "if (((_this select 0) lbData (_this select 1)) != '') then {[] call solar_60th_fnc_spawnerSpawn}";
        };

        class PreviewLabel: solar_60th_hud_dlgTab {
            idc = 300;
            text = "PREVIEW";
            x = QUOTE(PX(12)); y = QUOTE(PY(1.9)); w = QUOTE(PW(4.5)); h = QUOTE(PH(0.9));
        };
        class Preview: RscPicture {
            idc = 301;
            style = 2096; // picture, keep aspect ratio
            text = "";
            x = QUOTE(PX(12)); y = QUOTE(PY(2.8)); w = QUOTE(PW(19.5)); h = QUOTE(PH(8.2));
        };
        class VehicleName: solar_60th_hud_dlgText {
            idc = 302;
            size = QUOTE(PH(1.2));
            x = QUOTE(PX(12)); y = QUOTE(PY(11.2)); w = QUOTE(PW(19.5)); h = QUOTE(PH(1.5));
        };
        class VehicleInfo: solar_60th_hud_dlgText {
            idc = 303;
            x = QUOTE(PX(12)); y = QUOTE(PY(12.8)); w = QUOTE(PW(19.5)); h = QUOTE(PH(4.4));
            class Attributes {
                font = "PuristaMedium";
                color = "#dddddd";
                align = "left";
                valign = "top";
                shadow = 1;
            };
        };

        class Spawn: solar_60th_hud_dlgButton {
            idc = 400;
            text = "SPAWN";
            onButtonClick = "[] call solar_60th_fnc_spawnerSpawn";
            x = QUOTE(PX(12)); y = QUOTE(PY(17.4)); w = QUOTE(PW(5.5)); h = QUOTE(PH(1.1));
        };
        class Despawn: solar_60th_hud_dlgButton {
            idc = 401;
            text = "DESPAWN MINE";
            onButtonClick = "[] call solar_60th_fnc_spawnerDespawn";
            x = QUOTE(PX(17.8)); y = QUOTE(PY(17.4)); w = QUOTE(PW(5.5)); h = QUOTE(PH(1.1));
        };
        class Close: solar_60th_hud_dlgButton {
            idc = 411;
            text = "CLOSE";
            onButtonClick = "(ctrlParent (_this select 0)) closeDisplay 1";
            x = QUOTE(PX(27.7)); y = QUOTE(PY(17.4)); w = QUOTE(PW(3.8)); h = QUOTE(PH(1.1));
        };

        class Status: solar_60th_hud_dlgText {
            idc = 500;
            x = QUOTE(PX(0.5)); y = QUOTE(PY(18.9)); w = QUOTE(PW(31)); h = QUOTE(PH(0.9));
        };
    };
};
