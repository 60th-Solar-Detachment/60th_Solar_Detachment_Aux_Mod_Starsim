class CfgPatches {
    class solar_60th_equipment_WristRockets {
        units[] = {};
        weapons[] = {"solar_60th_WristRocket_Ammo"};
        requiredVersion = 2.02;
        requiredAddons[] = {"A3_Weapons_F", "ace_common", "ace_interaction", "IDA_VFX", "solar_60th_uniform_Vests"};
    };
};

// Wrist launcher, ARC vest only. Fire Ctrl+R, reload/swap Ctrl+Shift+R.
// Any item with solar_60th_wristRocket_round = 1 can be loaded (grapple hook lives in the grapple addon)
class CfgFunctions {
    class solar_60th {
        class wristRockets {
            file = "\z\solar_60th\addons\equipment\WristRockets\functions";
            class wristRocketInit { postInit = 1; };
            class hasWristRocket {};
            class wristRocketRounds {};
            class wristRocketAutoLoad {};
            class wristRocketLoad {};
            class wristRocketReload {};
            class wristRocketUnload {};
            class wristRocketFire {};
        };
    };
};

class CfgWeapons {
    class ACE_ItemCore;
    class CBA_MiscItem_ItemInfo;

    class solar_60th_WristRocket_Ammo: ACE_ItemCore {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Wrist Rocket Ammo";
        descriptionShort = "A single rocket for the ARC wrist launcher. Load it through ACE self-interaction.";
        class ItemInfo: CBA_MiscItem_ItemInfo {
            mass = 10;
        };
        solar_60th_wristRocket_round = 1;
        solar_60th_wristRocket_projectile = "solar_60th_R_WristRocket";
        solar_60th_wristRocket_speed = 100;
        solar_60th_wristRocket_onFired = "";
        solar_60th_wristRocket_name = "Wrist rocket";
        solar_60th_wristRocket_hudName = "RKT";
    };
};

class CfgAmmo {
    class R_PG32V_F;

    // same warhead as the 3AS B2 wrist rocket. thrust so it flies straight instead of lobbing
    class solar_60th_R_WristRocket: R_PG32V_F {
        author = "Caleb";
        model = "\A3\Weapons_F\Ammo\UGL_slug.p3d";
        hit = 100;
        indirectHit = 50;
        indirectHitRange = 6;
        warheadName = "HEAT";
        submunitionAmmo = ""; // RPG-42 has a tandem, we don't want it
        triggerOnImpact = 0;
        allowAgainstInfantry = 1;
        fuseDistance = 10;
        thrust = 220;
        thrustTime = 1.5;
        maxSpeed = 220;
        typicalSpeed = 200;
        airFriction = 0.05;
        sideAirFriction = 0.1;
        coefGravity = 0.25;
        timeToLive = 6;
        effectsMissileInit = "";
        effectsMissile = "solar_60th_WristRocket_Fly";
        muzzleEffect = "";
    };
};

class CfgLights {
    // unit orange, copied from IDA's missile light
    class solar_60th_WristRocket_Light {
        color[] = {255, 135, 40};
        diffuse[] = {255, 135, 40, 1};
        ambient[] = {0, 0, 0};
        brightness = 100;
        size = 1;
        intensity = 20000;
        dayLight = 1;
        useFlare = 1;
        flareSize = 1.2;
        flareMaxDistance = 3000;
        drawLight = 0;
        blinking = 0;
        class Attenuation {
            start = 0;
            constant = 0;
            linear = 0;
            quadratic = 1;
            hardLimitStart = 60;
            hardLimitEnd = 120;
        };
    };
};

// glow + IDA sparks + vanilla smoke trail
class solar_60th_WristRocket_Fly {
    class Light {
        simulation = "light";
        type = "solar_60th_WristRocket_Light";
        position[] = {0, 0, 0};
        intensity = 0.01;
        interval = 1;
        lifeTime = 1;
    };
    class Sparks {
        simulation = "particles";
        type = "IDA_GrenadeSparks";
        position[] = {0, 0, 0};
        intensity = 1;
        interval = 1;
        lifeTime = 1;
    };
    class Smoke {
        simulation = "particles";
        type = "Missile4";
        position[] = {0, 0, 0};
        intensity = 1;
        interval = 1;
        lifeTime = 1;
    };
};

class CfgVehicles {
    class Man;
    class CAManBase: Man {
        class ACE_SelfActions {
            class ACE_Equipment {
                // also shows if the grapple is loaded, to swap it out
                class solar_60th_WristRocket_Load {
                    displayName = "Load Wrist Rocket";
                    condition = "[_player] call solar_60th_fnc_hasWristRocket && {'solar_60th_WristRocket_Ammo' in (items _player)} && {!(_player getVariable ['solar_60th_wristRocket_loaded', false]) || {_player getVariable ['solar_60th_wristRocket_round', 'solar_60th_WristRocket_Ammo'] != 'solar_60th_WristRocket_Ammo'}}";
                    statement = "[_player, 'solar_60th_WristRocket_Ammo'] call solar_60th_fnc_wristRocketLoad";
                    exceptions[] = {"isNotInside", "isNotSitting"};
                };
                class solar_60th_WristRocket_Unload {
                    displayName = "Unload Wrist Launcher";
                    condition = "[_player] call solar_60th_fnc_hasWristRocket && {_player getVariable ['solar_60th_wristRocket_loaded', false]}";
                    statement = "[_player] call solar_60th_fnc_wristRocketUnload";
                    exceptions[] = {"isNotInside", "isNotSitting"};
                };
            };
        };
    };
};
