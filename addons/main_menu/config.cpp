class CfgPatches
{
    class solar_60th_main_menu
    {
        name = "60th Solar Detachment - Main Menu";
        author = "NiklasKy";
        requiredVersion = 2.0;
        requiredAddons[] =
        {
            "solar_60th_main",
            "A3_UI_F",
            "A3_Data_F_Enoch_Loadorder",
            "ace_arsenal"
        };
        units[] = {};
        weapons[] = {};
    };
};

class RscStandardDisplay;
class RscText;
class RscPicture;
class RscButton;
class RscPictureKeepAspect;
class RscActivePictureKeepAspect;
class RscControlsGroupNoHScrollbars;
class RscMainMenuSpotlight;

class solar_60th_RscMainMenuShortcutButton: RscButton
{
    type = 1;
    style = 48;
    w = "3.5 * (pixelW * pixelGrid * 2)";
    h = "3.5 * (pixelH * pixelGrid * 2)";
    colorText[] = {1, 1, 1, 1};
    colorDisabled[] = {1, 1, 1, 0.30};
    colorBackground[] = {0, 0, 0, 0};
    colorBackgroundActive[] = {0, 0, 0, 0};
    colorBackgroundDisabled[] = {0, 0, 0, 0};
    colorFocused[] = {0, 0, 0, 0};
    colorShadow[] = {0, 0, 0, 0};
    colorBorder[] = {0, 0, 0, 0};
    shadow = 0;
    borderSize = 0;
    offsetX = 0;
    offsetY = 0;
    offsetPressedX = 0;
    offsetPressedY = 0;
};

class RscDisplayMain: RscStandardDisplay
{
    text = "";
    enableDisplay = 0;
    delete Spotlight;
    onLoad = "['onLoad', _this, 'RscDisplayMain', 'init'] call (uiNamespace getVariable 'BIS_fnc_initDisplay'); (_this select 0) setVariable ['BIS_init', true]; uiNamespace setVariable ['RscDisplayMain_spotlightTime', -1]; {((_this select 0) displayCtrl _x) ctrlShow false} forEach [1020, 1021, 1022, 1060, 1061]";

    class ControlsBackground
    {
        delete MainMenuBackground;
        delete BackgroundTile;

        class Picture: RscPicture
        {
            text = "\z\solar_60th\addons\main_menu\data\solar_60th_background.jpg";
            x = "safeZoneX";
            y = "safeZoneY";
            w = "safeZoneW";
            h = "safeZoneH";
        };

        class LoadingPic: Picture {};

        class solar_60th_main_menu_vignette: RscText
        {
            idc = 960001;
            x = "safeZoneX";
            y = "safeZoneY";
            w = "safeZoneW";
            h = "safeZoneH";
            colorBackground[] = {0, 0, 0, 0.14};
        };
    };

    class controls
    {
        class BackgroundBar: RscText
        {
            show = 0;
            colorBackground[] = {0, 0, 0, 0};
        };

        class BackgroundCenter: BackgroundBar
        {
            show = 0;
        };

        class BackgroundBarLeft: RscPicture
        {
            show = 0;
            text = "";
        };

        class BackgroundBarRight: BackgroundBarLeft
        {
            show = 0;
        };

        class Footer: RscText
        {
            show = 0;
            text = "";
            colorBackground[] = {0, 0, 0, 0};
        };

        class Logo: RscPictureKeepAspect
        {
            show = 1;
            text = "\z\solar_60th\addons\data\60th_sd_logo_512_ca.paa";
            tooltip = "";
            onButtonClick = "";
            x = 0.365;
            y = "safeZoneY + 0.01";
            w = 0.27;
            h = 0.27;
        };

        class LogoApex: Logo
        {
            show = 1;
            text = "\z\solar_60th\addons\data\60th_sd_logo_512_ca.paa";
        };

        class BackgroundSpotlight: RscPicture
        {
            show = 0;
            text = "";
            x = -10;
            y = -10;
            w = 0;
            h = 0;
            colorText[] = {0, 0, 0, 0};
            onLoad = "(_this select 0) ctrlShow false";
        };

        class BackgroundSpotlightLeft: BackgroundSpotlight {};
        class BackgroundSpotlightRight: BackgroundSpotlight {};

        class Spotlight1: RscMainMenuSpotlight
        {
            idc = 1021;
            show = 0;
            x = -10;
            y = -10;
            w = 0;
            h = 0;
            onLoad = "(_this select 0) ctrlShow false";
        };

        class Spotlight2: RscText
        {
            idc = 1020;
            show = 0;
            x = -10;
            y = -10;
            w = 0;
            h = 0;
            onLoad = "(_this select 0) ctrlShow false";
        };

        class Spotlight3: RscMainMenuSpotlight
        {
            idc = 1022;
            show = 0;
            x = -10;
            y = -10;
            w = 0;
            h = 0;
            onLoad = "(_this select 0) ctrlShow false";
        };

        delete InfoMods;
        delete InfoDLCsOwned;
        delete InfoDLCs;
        delete InfoNews;
        delete InfoBranch;
        delete InfoVersion;
        delete AllMissions;
        delete ProofsOfConcept;

        class SpotlightPrev: RscActivePictureKeepAspect
        {
            idc = 1060;
            show = 0;
            text = "";
            x = -10;
            y = -10;
            w = 0;
            h = 0;
            onLoad = "(_this select 0) ctrlShow false";
        };

        class SpotlightNext: SpotlightPrev
        {
            idc = 1061;
            show = 0;
            onLoad = "(_this select 0) ctrlShow false";
        };

        class infomods: RscControlsGroupNoHScrollbars
        {
            show = 0;
            onLoad = "";
        };

        class infoDLCsOwned: infomods
        {
            show = 0;
            onLoad = "";
        };

        class infoDLCs: infoDLCsOwned
        {
            show = 0;
            onLoad = "";
        };

        class infoNews: infomods
        {
            show = 0;
            onLoad = "";
        };

        class infoVersion: infoNews
        {
            show = 0;
            onLoad = "";
        };

        delete ACE_news_apex;
        delete CAALogo;

        class solar_60th_main_menu_joinServer: RscButton
        {
            idc = 960012;
            type = 1;
            style = 48;
            text = "\z\solar_60th\addons\main_menu\data\solar_60th_join_button_ca.paa";
            x = "safeZoneX + (safeZoneW / 2) - 0.275";
            y = "safeZoneY + (safeZoneH / 2) - 0.0902";
            w = 0.55;
            h = 0.1804;
            tooltip = "Connect to the 60th Solar Detachment Arma 3 server";
            action = "connectToServer ['60thSolarDetachment.letmein.gg', 2302, '60thSD'];";
            onMouseEnter = "(_this select 0) ctrlSetText '\z\solar_60th\addons\main_menu\data\solar_60th_join_button_active_ca.paa'";
            onMouseExit = "(_this select 0) ctrlSetText '\z\solar_60th\addons\main_menu\data\solar_60th_join_button_ca.paa'";
            onMouseButtonDown = "(_this select 0) ctrlSetText '\z\solar_60th\addons\main_menu\data\solar_60th_join_button_ca.paa'";
            onMouseButtonUp = "(_this select 0) ctrlSetText '\z\solar_60th\addons\main_menu\data\solar_60th_join_button_active_ca.paa'";
            colorText[] = {1, 1, 1, 1};
            colorDisabled[] = {0, 0, 0, 0};
            colorBackground[] = {0, 0, 0, 0};
            colorBackgroundActive[] = {0, 0, 0, 0};
            colorBackgroundDisabled[] = {0, 0, 0, 0};
            colorFocused[] = {1, 1, 1, 0.90};
            colorShadow[] = {0, 0, 0, 0};
            colorBorder[] = {0, 0, 0, 0};
            shadow = 0;
            borderSize = 0;
            offsetX = 0;
            offsetY = 0;
            offsetPressedX = 0;
            offsetPressedY = 0;
        };

        class solar_60th_main_menu_edenShortcut: solar_60th_RscMainMenuShortcutButton
        {
            idc = 960013;
            text = "\z\solar_60th\addons\main_menu\data\solar_60th_main_menu_eden_icon_ca.paa";
            x = "safeZoneX + (1.25 * (pixelW * pixelGrid * 2))";
            y = "safeZoneY + safeZoneH - (8.75 * (pixelH * pixelGrid * 2))";
            tooltip = "Open Eden Editor";
            onButtonClick = "ctrlActivate ((ctrlParent (_this select 0)) displayCtrl 142);";
            onMouseEnter = "(_this select 0) ctrlSetText '\z\solar_60th\addons\main_menu\data\solar_60th_main_menu_eden_icon_hover_ca.paa'";
            onMouseExit = "(_this select 0) ctrlSetText '\z\solar_60th\addons\main_menu\data\solar_60th_main_menu_eden_icon_ca.paa'";
            onMouseButtonDown = "(_this select 0) ctrlSetText '\z\solar_60th\addons\main_menu\data\solar_60th_main_menu_eden_icon_ca.paa'";
            onMouseButtonUp = "(_this select 0) ctrlSetText '\z\solar_60th\addons\main_menu\data\solar_60th_main_menu_eden_icon_hover_ca.paa'";
        };

        class solar_60th_main_menu_arsenalShortcut: solar_60th_RscMainMenuShortcutButton
        {
            idc = 960014;
            text = "\z\solar_60th\addons\main_menu\data\solar_60th_main_menu_arsenal_icon_ca.paa";
            x = "safeZoneX + (1.25 * (pixelW * pixelGrid * 2))";
            y = "safeZoneY + safeZoneH - (4.75 * (pixelH * pixelGrid * 2))";
            tooltip = "Open ACE Arsenal";
            action = "playMission ['', '\z\ace\addons\arsenal\missions\Arsenal.VR'];";
            onMouseEnter = "(_this select 0) ctrlSetText '\z\solar_60th\addons\main_menu\data\solar_60th_main_menu_arsenal_icon_hover_ca.paa'";
            onMouseExit = "(_this select 0) ctrlSetText '\z\solar_60th\addons\main_menu\data\solar_60th_main_menu_arsenal_icon_ca.paa'";
            onMouseButtonDown = "(_this select 0) ctrlSetText '\z\solar_60th\addons\main_menu\data\solar_60th_main_menu_arsenal_icon_ca.paa'";
            onMouseButtonUp = "(_this select 0) ctrlSetText '\z\solar_60th\addons\main_menu\data\solar_60th_main_menu_arsenal_icon_hover_ca.paa'";
        };
    };
};
