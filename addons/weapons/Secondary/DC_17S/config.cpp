class CfgPatches {
    class solar_60th_weapons_DC_17S {
        units[] = {};
        weapons[] = {"solar_60th_DC17S", "solar_60th_DC17S_Dual"};
        magazines[] = {"solar_60th_3Rnd_DC17S_Flare_Purple"};
        ammo[] = {"solar_60th_F_DC17S_Purple"};
        requiredVersion = 2.0;
        requiredAddons[] = {"A3_Weapons_F", "3AS_Weapons_Republic_DC17S"};
    };
};

// Second muzzle on the DC-17S and DC-17S Dual: a purple signal flare, in place of 3AS's stun shot.
// Switch to it with the switch weapon mode / muzzle key. Fires the solar_60th_3Rnd_DC17S_Flare_Purple
// cartridge: up and out at 90 m/s, lights after 3 seconds and burns purple like a 40 mm flare.

class CfgAmmo {
    // Vanilla 40 mm UGL flare
    class F_40mm_White;

    class solar_60th_F_DC17S_Purple: F_40mm_White {
        lightColor[] = {0.45, 0.15, 0.55, 0};
        smokeColor[] = {0.45, 0.15, 0.55, 0};
    };
};

class CfgMagazines {
    class UGL_FlareWhite_F;

    class solar_60th_3Rnd_DC17S_Flare_Purple: UGL_FlareWhite_F {
        author = "Caleb";
        scope = 2;
        scopeArsenal = 2;
        displayName = "[60th] DC-17S Purple Flare (3 Rnd)";
        displayNameShort = "Purple Flare";
        descriptionShort = "Purple signal flare cartridge for the DC-17S flare muzzle.";
        ammo = "solar_60th_F_DC17S_Purple";
        count = 3;
        initSpeed = 90;
        mass = 6;
    };
};

class CfgMagazineWells {
    class solar_60th_DC17S_Flare {
        solar_60th_Flares[] = {"solar_60th_3Rnd_DC17S_Flare_Purple"};
    };
};

class CfgWeapons {
    // 3AS
    class 3AS_DC17S_F;
    class 3AS_DC17S_Dual_F;
    class TAS_Stun_F;
    class TAS_Stun_Pistol_F: TAS_Stun_F {
        class Single;
    };

    // The flare muzzle: built on 3AS's stun muzzle so it switches and reloads the same way, with the UGL thump
    class solar_60th_DC17S_Flare: TAS_Stun_Pistol_F {
        displayName = "Flare";
        magazines[] = {"solar_60th_3Rnd_DC17S_Flare_Purple"};
        magazineWell[] = {"solar_60th_DC17S_Flare"};
        discreteDistance[] = {50};
        discreteDistanceInitIndex = 0;
        class Single: Single {
            sounds[] = {"StandardSound"};
            class BaseSoundModeType;
            class StandardSound: BaseSoundModeType {
                soundSetShot[] = {};
                begin1[] = {"A3\Sounds_F\arsenal\weapons\UGL\UGL_01", 0.70794576, 1, 200};
                soundBegin[] = {"begin1", 1};
            };
            reloadTime = 1;
        };
    };

    class solar_60th_DC17S: 3AS_DC17S_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC17S";
        displayName = "[60th] DC-17S";
        muzzles[] = {"this", "solar_60th_DC17S_Flare"}; // flare replaces 3AS's stun shot
        class solar_60th_DC17S_Flare: solar_60th_DC17S_Flare {};
    };

    class solar_60th_DC17S_Dual: 3AS_DC17S_Dual_F {
        scope = 2;
        scopeArsenal = 2;
        baseWeapon = "solar_60th_DC17S_Dual";
        displayName = "[60th] DC-17S Dual";
        muzzles[] = {"this", "solar_60th_DC17S_Flare"}; // flare replaces 3AS's stun shot
        class solar_60th_DC17S_Flare: solar_60th_DC17S_Flare {};
    };
};
