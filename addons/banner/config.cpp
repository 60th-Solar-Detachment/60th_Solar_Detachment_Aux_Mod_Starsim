class CfgPatches
{
    class solar_60th_banner
    {
        name = "60th Solar Detachment - Banner";
        author = "60th Solar Detachment";
        requiredVersion = 2.18;
        requiredAddons[] = {"solar_60th_main", "A3_Structures_F"};
        units[] = {"sd60_banner_solar_1x3"};
        weapons[] = {};
    };
};

class CfgEditorCategories
{
    class solar_60th_banner_category
    {
        // Keep this distinct from faction names so Zeus Enhanced retains the category.
        displayName = "[60th] Solar Detachment - Banners";
    };
};

class CfgEditorSubcategories
{
    class solar_60th_banner_subcategory
    {
        displayName = "Static Banners";
    };
};

class CfgVehicles
{
    class House_F;

    // Preserve the prototype class name for missions that already place this banner.
    class sd60_banner_solar_1x3: House_F
    {
        author = "60th Solar Detachment";
        scope = 2;
        scopeCurator = 2;
        displayName = "[60th] Banner (Solar, 1 x 3 m)";
        editorCategory = "solar_60th_banner_category";
        editorSubcategory = "solar_60th_banner_subcategory";
        editorPreview = "\z\solar_60th\addons\banner\data\editor_preview_solar_3m.jpg";
        model = "\z\solar_60th\addons\banner\sd60_banner_solar_1x3.p3d";
        simulation = "house";
        destrType = "DestructNo";
        armor = 1000;
        mapSize = 1;
        vehicleClass = "Structures";
        icon = "iconObject_1x1";
        cost = 0;
        hiddenSelections[] = {"camo_front", "camo_back"};
        hiddenSelectionsTextures[] =
        {
            "\z\solar_60th\addons\banner\data\banner_solar_3m_co.paa",
            "\z\solar_60th\addons\banner\data\banner_solar_3m_co.paa"
        };
        hiddenSelectionsMaterials[] =
        {
            "\z\solar_60th\addons\banner\data\banner_cloth.rvmat",
            "\z\solar_60th\addons\banner\data\banner_cloth.rvmat"
        };
    };
};
