class CfgPatches {
    class solar_60th_weapons_GL_Smokes {
        units[] = {};
        weapons[] = {};
        magazines[] = {
            "solar_60th_3UGL_ImpactSmoke_White",
            "solar_60th_3UGL_ImpactSmoke_Red",
            "solar_60th_3UGL_ImpactSmoke_Green",
            "solar_60th_3UGL_ImpactSmoke_Blue",
            "solar_60th_3UGL_ImpactSmoke_Yellow",
            "solar_60th_3UGL_ImpactSmoke_Purple",
            "solar_60th_3UGL_ImpactSmoke_Orange"
        };
        requiredVersion = 2.0;
        requiredAddons[] = {"cba_xeh", "A3_Weapons_F", "3AS_Weapons"};
    };
};

// Impact smoke: the shell is a harmless 40mm round that explodes on contact (no bounce).
// When it explodes, fn_impactSmokeFired spawns the 3AS smoke canister named in solar_60th_impactSmoke at that spot.
class CfgFunctions {
    class solar_60th {
        class impactSmoke {
            file = "\z\solar_60th\addons\weapons\GL_Ammo\Smokes\functions";
            class impactSmokeFired {};
        };
    };
};

class Extended_FiredBIS_EventHandlers {
    class CAManBase {
        class solar_60th_impactSmoke {
            firedBIS = "_this call solar_60th_fnc_impactSmokeFired";
        };
    };
};

class CfgAmmo {
    // Vanilla
    class G_40mm_HE;
    // 3AS
    class 3AS_MK55_Smoke;
    class 3AS_MK55_Smoke_Red;
    class 3AS_MK55_Smoke_Green;
    class 3AS_MK55_Smoke_Blue;
    class 3AS_MK55_Smoke_Yellow;
    class 3AS_MK55_Smoke_Purple;
    class 3AS_MK55_Smoke_Orange;

    // Smoke canisters spawned on impact: the 3AS canisters, but smoking straight away
    // (smoke grenades normally wait explosionTime = 2 seconds before smoking)
    class solar_60th_ImpactSmoke_Canister_White: 3AS_MK55_Smoke {
        explosionTime = 0.01;
    };
    class solar_60th_ImpactSmoke_Canister_Red: 3AS_MK55_Smoke_Red {
        explosionTime = 0.01;
    };
    class solar_60th_ImpactSmoke_Canister_Green: 3AS_MK55_Smoke_Green {
        explosionTime = 0.01;
    };
    class solar_60th_ImpactSmoke_Canister_Blue: 3AS_MK55_Smoke_Blue {
        explosionTime = 0.01;
    };
    class solar_60th_ImpactSmoke_Canister_Yellow: 3AS_MK55_Smoke_Yellow {
        explosionTime = 0.01;
    };
    class solar_60th_ImpactSmoke_Canister_Purple: 3AS_MK55_Smoke_Purple {
        explosionTime = 0.01;
    };
    class solar_60th_ImpactSmoke_Canister_Orange: 3AS_MK55_Smoke_Orange {
        explosionTime = 0.01;
    };

    // The fired shell: bursts on contact with no damage, effect or sound, then the canister is spawned
    class solar_60th_G_40mm_ImpactSmoke_White: G_40mm_HE {
        author = "Caleb";
        hit = 0;
        indirectHit = 0;
        indirectHitRange = 0;
        fuseDistance = 0;
        deflecting = 0;
        explosionEffects = "";
        CraterEffects = "";
        // silence every explosion sound G_40mm_HE carries (hit sounds + sound set + effect)
        explosionSoundEffect = "";
        SoundSetExplosion[] = {};
        soundHit[] = {"", 0, 1};
        multiSoundHit[] = {};
        // no screen shake on landing (G_40mm_HE shakes up to ~75m)
        class CamShakeExplode {
            power = 0;
            duration = 0;
            frequency = 20;
            distance = 0;
        };
        class CamShakeHit {
            power = 0;
            duration = 0;
            frequency = 20;
            distance = 0;
        };
        ace_frag_enabled = 0;
        ace_frag_skip = 1;
        model = "\A3\weapons_f\Ammo\UGL_slug";
        solar_60th_impactSmoke = "solar_60th_ImpactSmoke_Canister_White";
    };
    class solar_60th_G_40mm_ImpactSmoke_Red: solar_60th_G_40mm_ImpactSmoke_White {
        solar_60th_impactSmoke = "solar_60th_ImpactSmoke_Canister_Red";
    };
    class solar_60th_G_40mm_ImpactSmoke_Green: solar_60th_G_40mm_ImpactSmoke_White {
        solar_60th_impactSmoke = "solar_60th_ImpactSmoke_Canister_Green";
    };
    class solar_60th_G_40mm_ImpactSmoke_Blue: solar_60th_G_40mm_ImpactSmoke_White {
        solar_60th_impactSmoke = "solar_60th_ImpactSmoke_Canister_Blue";
    };
    class solar_60th_G_40mm_ImpactSmoke_Yellow: solar_60th_G_40mm_ImpactSmoke_White {
        solar_60th_impactSmoke = "solar_60th_ImpactSmoke_Canister_Yellow";
    };
    class solar_60th_G_40mm_ImpactSmoke_Purple: solar_60th_G_40mm_ImpactSmoke_White {
        solar_60th_impactSmoke = "solar_60th_ImpactSmoke_Canister_Purple";
    };
    class solar_60th_G_40mm_ImpactSmoke_Orange: solar_60th_G_40mm_ImpactSmoke_White {
        solar_60th_impactSmoke = "solar_60th_ImpactSmoke_Canister_Orange";
    };
};

class CfgMagazines {
    // 3AS
    class 3AS_3UGL_MK55_Smoke_White_shell;
    class 3AS_3UGL_MK55_Smoke_Red_shell;
    class 3AS_3UGL_MK55_Smoke_Green_shell;
    class 3AS_3UGL_MK55_Smoke_Blue_shell;
    class 3AS_3UGL_MK55_Smoke_Yellow_shell;
    class 3AS_3UGL_MK55_Smoke_Purple_shell;
    class 3AS_3UGL_MK55_Smoke_Orange_shell;

    class solar_60th_3UGL_ImpactSmoke_White: 3AS_3UGL_MK55_Smoke_White_shell {
        author = "Caleb";
        displayName = "[60th] 3Rnd Impact Smoke (White)";
        displayNameShort = "Impact Smoke (White)";
        descriptionShort = "Smoke round that deploys where it lands, with no bounce.";
        ammo = "solar_60th_G_40mm_ImpactSmoke_White";
    };
    class solar_60th_3UGL_ImpactSmoke_Red: 3AS_3UGL_MK55_Smoke_Red_shell {
        author = "Caleb";
        displayName = "[60th] 3Rnd Impact Smoke (Red)";
        displayNameShort = "Impact Smoke (Red)";
        descriptionShort = "Smoke round that deploys where it lands, with no bounce.";
        ammo = "solar_60th_G_40mm_ImpactSmoke_Red";
    };
    class solar_60th_3UGL_ImpactSmoke_Green: 3AS_3UGL_MK55_Smoke_Green_shell {
        author = "Caleb";
        displayName = "[60th] 3Rnd Impact Smoke (Green)";
        displayNameShort = "Impact Smoke (Green)";
        descriptionShort = "Smoke round that deploys where it lands, with no bounce.";
        ammo = "solar_60th_G_40mm_ImpactSmoke_Green";
    };
    class solar_60th_3UGL_ImpactSmoke_Blue: 3AS_3UGL_MK55_Smoke_Blue_shell {
        author = "Caleb";
        displayName = "[60th] 3Rnd Impact Smoke (Blue)";
        displayNameShort = "Impact Smoke (Blue)";
        descriptionShort = "Smoke round that deploys where it lands, with no bounce.";
        ammo = "solar_60th_G_40mm_ImpactSmoke_Blue";
    };
    class solar_60th_3UGL_ImpactSmoke_Yellow: 3AS_3UGL_MK55_Smoke_Yellow_shell {
        author = "Caleb";
        displayName = "[60th] 3Rnd Impact Smoke (Yellow)";
        displayNameShort = "Impact Smoke (Yellow)";
        descriptionShort = "Smoke round that deploys where it lands, with no bounce.";
        ammo = "solar_60th_G_40mm_ImpactSmoke_Yellow";
    };
    class solar_60th_3UGL_ImpactSmoke_Purple: 3AS_3UGL_MK55_Smoke_Purple_shell {
        author = "Caleb";
        displayName = "[60th] 3Rnd Impact Smoke (Purple)";
        displayNameShort = "Impact Smoke (Purple)";
        descriptionShort = "Smoke round that deploys where it lands, with no bounce.";
        ammo = "solar_60th_G_40mm_ImpactSmoke_Purple";
    };
    class solar_60th_3UGL_ImpactSmoke_Orange: 3AS_3UGL_MK55_Smoke_Orange_shell {
        author = "Caleb";
        displayName = "[60th] 3Rnd Impact Smoke (Orange)";
        displayNameShort = "Impact Smoke (Orange)";
        descriptionShort = "Smoke round that deploys where it lands, with no bounce.";
        ammo = "solar_60th_G_40mm_ImpactSmoke_Orange";
    };
};

// Every 60th GL rifle loads from solar_60th_GL_Magwell (see Primary/*/config.cpp)
class CfgMagazineWells {
    class solar_60th_GL_Magwell {
        solar_60th_Smokes[] = {
            "solar_60th_3UGL_ImpactSmoke_White",
            "solar_60th_3UGL_ImpactSmoke_Red",
            "solar_60th_3UGL_ImpactSmoke_Green",
            "solar_60th_3UGL_ImpactSmoke_Blue",
            "solar_60th_3UGL_ImpactSmoke_Yellow",
            "solar_60th_3UGL_ImpactSmoke_Purple",
            "solar_60th_3UGL_ImpactSmoke_Orange"
        };
    };
};
