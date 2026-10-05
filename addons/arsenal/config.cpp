class CfgPatches
{
    class solar_60th_arsenal
    {
        name = "60th Solar Detachment - Database Arsenal";
        author = "NiklasKy";
        requiredVersion = 2.18;
        requiredAddons[] =
        {
            "solar_60th_main",
            "3AS_Prop_Crates",
            "cba_main",
            "cba_xeh",
            "ace_common",
            "ace_arsenal",
            "ace_dragging",
            "ace_interact_menu"
        };
        units[] = {"solar_60th_arsenal_box"};
        weapons[] = {};
    };
};

class CfgFunctions
{
    class Solar_60th
    {
        tag = "solar_60th";

        class Arsenal
        {
            file = "z\solar_60th\addons\arsenal\functions";

            class addArsenalActions {};
            class applyKit {};
            class configureArsenalBox {};
            class getAbnDefaultLoadout {};
            class getArcDefaultLoadout {};
            class getArfDefaultLoadout {};
            class getCombatEngineerDefaultLoadout {};
            class getCqcDefaultLoadout {};
            class getEmbeddedSnapshot {};
            class getMarksmanDefaultLoadout {};
            class getMedicDefaultLoadout {};
            class initClient {postInit = 1;};
            class receiveSnapshot {};
            class resetPerms {};
            class setEngineerPerms {};
            class setMedicAdvancedPerms {};
            class setMedicBasicPerms {};
            class setPilotPerms {};
            class validateSnapshot {};
        };
    };
};

class CfgRemoteExec
{
    class Functions
    {
        class solar_60th_fnc_receiveSnapshot
        {
            allowedTargets = 1;
            jip = 1;
        };
    };
};

class CfgEditorCategories
{
    class solar_60th_editorCategory
    {
        // ZEN removes empty-tree categories whose display name matches a unit faction.
        displayName = "[60th] Solar Detachment - Supplies";
    };
};

class CfgEditorSubcategories
{
    class solar_60th_editorSubcategory_Crates
    {
        displayName = "Crates";
    };
};

class CfgVehicles
{
    class 3AS_Supply_Large_Ammo_Prop;

    class solar_60th_arsenal_box: 3AS_Supply_Large_Ammo_Prop
    {
        author = "NiklasKy";
        displayName = "[60th] Arsenal";
        editorCategory = "solar_60th_editorCategory";
        editorSubcategory = "solar_60th_editorSubcategory_Crates";
        scope = 2;
        scopeCurator = 2;
        disableInventory = 1;
        ace_dragging_canDrag = 0;
        ace_dragging_canCarry = 0;
        hiddenSelections[] = {"camo1"};
        hiddenSelectionsTextures[] =
        {
            "z\solar_60th\addons\arsenal\data\solar_60th_arsenal_crate_co.paa"
        };
    };
};

class Extended_InitPost_EventHandlers
{
    class solar_60th_arsenal_box
    {
        class solar_60th_arsenal_init
        {
            init = "if (hasInterface) then {[(_this select 0)] call solar_60th_fnc_addArsenalActions};";
        };
    };
};
