#include "..\..\script_attachments.hpp"

class CowsSlot;
class MuzzleSlot;
class PointerSlot;
class UnderBarrelSlot;

class CfgPatches {
    class solar_60th_weapons_Z6 {
        units[] = {};
        weapons[] = {"solar_60th_Z6"};
        requiredVersion = 2.0;
        requiredAddons[] = {"IDA_Republic", ATTACHMENT_ADDONS};
    };
};

class CfgWeapons {
    // Indecisive Armoury
    class arifle_MX_Base_F;
    class IDA_Z6: arifle_MX_Base_F { class WeaponSlotsInfo; };

    // Takes no attachments at all
    class solar_60th_Z6: IDA_Z6 {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_Z6";
        displayName = "[60th] Z-6 Rotary Cannon";
        NO_SLOTS;
    };
};
