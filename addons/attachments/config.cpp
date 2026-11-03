class CfgPatches {
    class solar_60th_attachments {
        name = "60th Solar Detachment - Attachments";
        author = "Caleb";
        units[] = {};
        weapons[] = {"solar_60th_muzzle_DC17S_Suppressor"};
        requiredVersion = 2.0;
        requiredAddons[] = {"3AS_Main", "3AS_Weapons_ACC"};
    };
};

// The 60th's own attachments. Which weapon takes what is in each weapon's config (weapons\Primary\<weapon>), with the
// shared lists in weapons\script_attachments.hpp

class CfgSoundShaders {
    // Muffled blaster: 3AS's DC-15S shot, quiet and short range
    class solar_60th_Blaster_Suppressed_SoundShader {
        samples[] = {
            {"3AS\3AS_Main\Sounds\DC15S\DC15s_Shot_1.ogg", 1},
            {"3AS\3AS_Main\Sounds\DC15S\DC15S_Shot_2.ogg", 1},
            {"3AS\3AS_Main\Sounds\DC15S\DC15S_Shot_3.ogg", 1},
            {"3AS\3AS_Main\Sounds\DC15S\DC15S_Shot_4.ogg", 1}
        };
        volume = 0.35;
        range = 150;
    };
};

// Played by every quieted fire mode (QUIET in weapons\script_attachments.hpp) while the suppressor is on
class CfgSoundSets {
    class solar_60th_Blaster_Suppressed_SoundSet {
        soundShaders[] = {"solar_60th_Blaster_Suppressed_SoundShader"};
        volumeFactor = 1;
        volumeCurve = "InverseSquare2Curve";
        sound3DProcessingType = "WeaponMediumShot3DProcessingType";
        distanceFilter = "weaponShotDistanceFreqAttenuationFilter";
        occlusionFactor = 0.5;
        obstructionFactor = 0.3;
        spatial = 1;
        doppler = 0;
        loop = 0;
    };
};

class CfgWeapons {
    // 3AS
    class ItemCore;
    class 3AS_muzzle_DC17S_F: ItemCore { class ItemInfo; };

    // 3AS's DC-17S barrel as a suppressor: same handling (+25% damage and velocity, tighter spread), but the
    // weapon plays its suppressed sound (the muffled blaster above) and AI barely hear or see the shot
    class solar_60th_muzzle_DC17S_Suppressor: 3AS_muzzle_DC17S_F {
        author = "Caleb";
        displayName = "[60th] DC-17S Suppressor";
        descriptionShort = "Suppressed DC-17S barrel for 60th primaries. Muffles the shot and hides it from AI.";
        class ItemInfo: ItemInfo {
            soundTypeIndex = 1;
            class AmmoCoef {
                hit = 1.25;
                typicalSpeed = 1;
                airFriction = 1;
                visibleFire = 0.3;
                audibleFire = 0.04;
                visibleFireTime = 0.5;
                audibleFireTime = 0.5;
                cost = 1;
            };
        };
    };
};
