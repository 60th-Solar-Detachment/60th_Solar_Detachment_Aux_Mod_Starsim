class CfgPatches {
    class solar_60th_weapons_DC_15M {
        units[] = {};
        weapons[] = {"solar_60th_DC15M_SMG", "solar_60th_DC15M_Sniper", "solar_60th_DC15M_GL"};
        requiredVersion = 2.06;
        requiredAddons[] = {"rri_armoury_weapons_dc15m"};
    };
};

class CfgWeapons {
    // Rowdy Rodent Industries Armoury (SOB). Keeps RRI's own scopes, rails and magazines
    class rri_armoury_weapon_dc15m_smg;
    class rri_armoury_weapon_dc15m_sniper;
    class rri_armoury_weapon_dc15m_gl;

    // RRI lets every DC-15M convert into every other one (ACE self-interaction, rri_weapons_core). Ours only go
    // between the SMG and GL, so the Sniper can't convert at all
    class solar_60th_DC15M_SMG: rri_armoury_weapon_dc15m_smg {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15M_SMG";
        displayName = "[60th] DC-15M SMG";
        rri_weapons_core_convertibleTo[] = {{"solar_60th_DC15M_GL", 3}};
    };
    class solar_60th_DC15M_Sniper: rri_armoury_weapon_dc15m_sniper {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15M_Sniper";
        displayName = "[60th] DC-15M Sniper";
        rri_weapons_core_convertibleTo[] = {};
    };
    class solar_60th_DC15M_GL: rri_armoury_weapon_dc15m_gl {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC15M_GL";
        displayName = "[60th] DC-15M GL";
        rri_weapons_core_convertibleTo[] = {{"solar_60th_DC15M_SMG", 3}};
    };
};
