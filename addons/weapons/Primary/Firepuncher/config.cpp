// 773 Firepuncher on Indecisive Armoury's model, with its own cells and plasma ammo.
// Ammo, magazines, recoil and scope are from the WPBC (104th BC) Firepuncher configs, used with permission
#include "..\..\script_attachments.hpp"

class CowsSlot;
class MuzzleSlot;
class UnderBarrelSlot;

class CfgPatches {
    class solar_60th_weapons_Firepuncher {
        units[] = {};
        weapons[] = {"solar_60th_Firepuncher"};
        magazines[] = {"solar_60th_773_mag", "solar_60th_773_HP_mag"};
        ammo[] = {"solar_60th_773_BluePlasma", "solar_60th_773HP_BluePlasma"};
        requiredVersion = 2.0;
        requiredAddons[] = {"IDA_Republic", "IDA_Ammo", "3AS_Weapons", ATTACHMENT_ADDONS};
    };
};

class CfgRecoils {
    class Default;
    class solar_60th_recoil_773FP: Default {
        muzzleOuter[] = {0.30000001, 0.75, 0.30000001, 0.30000001};
        muzzleInner[] = {0, 0, 0.1, 0.1};
        kickBack[] = {0.02, 0.039999999};
        permanent = 0.1;
        temporary = 0.0099999998;
    };
};

class CfgAmmo {
    // 3AS
    class 3AS_EC100_BluePlasma;
    class 3AS_EC60_BluePlasma;

    // Shared by both cells: flat, fast plasma bolt with no drag, IDA's impact effect
    #define FP_PLASMA \
        coefGravity = 0.02; \
        waterFriction = -0.0099999998; \
        deflecting = 0; \
        airFriction = 0; \
        brightness = 1000; \
        flareSize = 5; \
        effectFlare = "FlareShell"; \
        ACE_damageType = "plasma"; \
        ExplosionEffects = "IDA_ImpactEffect"

    class solar_60th_773HP_BluePlasma: 3AS_EC100_BluePlasma {
        hit = 50;
        FP_PLASMA;
    };
    class solar_60th_773_BluePlasma: 3AS_EC60_BluePlasma {
        hit = 30;
        FP_PLASMA;
    };
};

class CfgMagazines {
    // Indecisive Armoury
    class IDA_Blaster_Cell_Power4_10Rnd_Blue;

    class solar_60th_773_mag: IDA_Blaster_Cell_Power4_10Rnd_Blue {
        author = "Caleb";
        JLTS_hasElectronics = 1;
        JLTS_hasEMPProtection = 0;
        displayName = "[60th] 15 Rnd 773 Firepuncher Standard Cell";
        displayNameShort = "15 Rnd 773 Cell";
        descriptionShort = "Charge cell used by the 773 platform.";
        ammo = "solar_60th_773_BluePlasma";
        count = 15;
        initSpeed = 1200;
    };
    class solar_60th_773_HP_mag: IDA_Blaster_Cell_Power4_10Rnd_Blue {
        author = "Caleb";
        JLTS_hasElectronics = 1;
        JLTS_hasEMPProtection = 0;
        displayName = "[60th] 5 Rnd 773 Firepuncher High Power Cell";
        displayNameShort = "5 Rnd High Power 773 Cell";
        descriptionShort = "High power charge cell used by the 773 platform.";
        ammo = "solar_60th_773HP_BluePlasma";
        count = 5;
        initSpeed = 1200;
    };
};

class CfgWeapons {
    // Indecisive Armoury
    class arifle_MX_Base_F;
    class IDA_773Firepuncher: arifle_MX_Base_F {
        class WeaponSlotsInfo;
    };

    // Built-in scope only (no optic slot), no muzzle, 60th bipods. Same classname as before, so loadouts keep it
    class solar_60th_Firepuncher: IDA_773Firepuncher {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        baseWeapon = "solar_60th_Firepuncher";
        displayName = "[60th] 773 Firepuncher";
        ace_overheating_dispersion = 0;
        recoil = "solar_60th_recoil_773FP";
        magazines[] = {"solar_60th_773_mag", "solar_60th_773_HP_mag"};
        magazineWell[] = {};
        modelOptics = "3AS\3AS_Weapons\Data\3AS_2D_Optic.p3d";
        class OpticsModes {
            class IDA_773Firepuncher_Scope {
                opticsID = 1;
                useModelOptics = 1;
                opticsPPEffects[] = {"OpticsCHAbera5", "OpticsBlur5"};
                opticsDisablePeripherialVision = 0.67000002;
                opticsZoomMin = 0.015;
                opticsZoomMax = 0.2;
                opticsZoomInit = 0.2;
                memoryPointCamera = "opticView";
                visionMode[] = {"Normal", "NVG", "TI"};
                thermalMode[] = {0};
                opticsFlare = "true";
                distanceZoomMin = 100;
                distanceZoomMax = 100;
                cameraDir = "";
            };
        };
        class WeaponSlotsInfo: WeaponSlotsInfo {
            class CowsSlot: CowsSlot {
                compatibleItems[] = {};
            };
            class MuzzleSlot: MuzzleSlot {
                compatibleItems[] = {};
            };
            // 60th bipods plus the one IDA links to it
            class UnderBarrelSlot: UnderBarrelSlot {
                compatibleItems[] = {"3AS_bipod_DC15L_F", "3AS_bipod_VK38X_F", "bipod_01_F_blk"};
            };
        };
    };
};
