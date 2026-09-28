class CfgPatches {
    class solar_60th_weapons_Z6 {
        units[] = {};
        weapons[] = {"solar_60th_Z6"};
        requiredVersion = 2.0;
        requiredAddons[] = {"IDA_Republic"};
    };
};

class CfgWeapons {
    // Indecisive Armoury
    class IDA_Z6;

    class solar_60th_Z6: IDA_Z6 {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_Z6";
        displayName = "[60th] Z-6 Rotary Cannon";
    };
};
