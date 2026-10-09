class CfgPatches
{
    class solar_60th_zeus
    {
        name = "60th Solar Detachment - Zeus";
        author = "NiklasKy";
        requiredVersion = 2.18;
        requiredAddons[] =
        {
            "solar_60th_main",
            "A3_Modules_F_Curator_Curator",
            "cba_main",
            "cba_xeh"
        };
        units[] = {};
        weapons[] = {};
    };
};

class CfgFunctions
{
    class Solar_60th
    {
        tag = "solar_60th";

        class Zeus
        {
            file = "z\solar_60th\addons\zeus\functions";

            class initZeusAddons {postInit = 1;};
            class registerCuratorAddons {};
        };
    };
};

class Extended_InitPost_EventHandlers
{
    class ModuleCurator_F
    {
        class solar_60th_zeus_init
        {
            init = "if (isServer) then {[(_this select 0)] call solar_60th_fnc_registerCuratorAddons};";
        };
    };
};
