class CfgPatches {
    class solar_60th_grapple {
        name = "60th Solar Detachment - Grapple";
        author = "Caleb";
        units[] = {};
        weapons[] = {"solar_60th_WristGrapple_Ammo"};
        magazines[] = {"solar_60th_1Rnd_Grapple_shell"};
        requiredVersion = 2.10;
        requiredAddons[] = {"cba_xeh", "cba_settings", "ace_common", "ace_interact_menu", "ace_weaponselect", "A3_Weapons_F", "solar_60th_equipment_WristRockets"};
    };
};

// Grapple hook: fire a grapple round at a ledge and, if it catches, a rope hangs from the edge for anyone to climb.
// The round is tracked on the shooter's machine (fn_grappleTrack). Where it bursts, fn_grappleFindLedge looks for a
// ledge you can stand on, and the server hangs the rope (fn_grappleCreateRope). Climbing is ACE self-interaction or
// the scroll wheel (fn_grappleInit) at either end of the rope. On the rope you hang off it against the wall and can
// shoot, the way Advanced Urban Rappelling does it (its movement, animations and sounds are ported in, MIT, see
// LICENSE_AUR.txt), so AUR isn't needed.
class CfgFunctions {
    class solar_60th {
        class grapple {
            file = "\z\solar_60th\addons\grapple\functions";
            class grappleInit { postInit = 1; };
            class grappleFired {};
            class grappleTrack {};
            class grappleImpact {};
            class grappleFindLedge {};
            class grappleCreateRope {};
            class grappleRemoveRope {};
            class grappleSetHanging {};
            class grappleNearestRope {};
            class grappleFindRappel {};
            class grappleCanRappel {};
            class grappleClimb {};
            class grappleRopeRemote {};
        };
    };
};

class CfgSounds {
    class solar_60th_Rope_Loop {
        name = "solar_60th_Rope_Loop";
        sound[] = {"\z\solar_60th\addons\grapple\sounds\AUR_Rappel_Loop.ogg", 1.7782794, 1};
        titles[] = {0, ""};
    };
    class solar_60th_Rope_Start {
        name = "solar_60th_Rope_Start";
        sound[] = {"\z\solar_60th\addons\grapple\sounds\AUR_Rappel_Start.ogg", 3.1622777, 1};
        titles[] = {0, ""};
    };
    class solar_60th_Rope_End {
        name = "solar_60th_Rope_End";
        sound[] = {"\z\solar_60th\addons\grapple\sounds\AUR_Rappel_End.ogg", 3.1622777, 1};
        titles[] = {0, ""};
    };
};

#include "CfgMoves.hpp"

class Extended_PreInit_EventHandlers {
    class solar_60th_grapple {
        init = "call compileScript ['\z\solar_60th\addons\grapple\XEH_preInit.sqf']";
    };
};

class Extended_FiredBIS_EventHandlers {
    class CAManBase {
        class solar_60th_grapple {
            firedBIS = "_this call solar_60th_fnc_grappleFired";
        };
    };
};

class CfgAmmo {
    // Vanilla
    class G_40mm_HE;

    // The grapple hook shell: bursts on contact with no damage, effect or sound (same as the impact smoke shell).
    // solar_60th_grapple = 1 is what fn_grappleFired looks for
    class solar_60th_G_40mm_Grapple: G_40mm_HE {
        author = "Caleb";
        hit = 0;
        indirectHit = 0;
        indirectHitRange = 0;
        fuseDistance = 0;
        deflecting = 0;
        explosionEffects = "";
        CraterEffects = "";
        explosionSoundEffect = "";
        SoundSetExplosion[] = {};
        soundHit[] = {"", 0, 1};
        multiSoundHit[] = {};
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
        solar_60th_grapple = 1;
    };
};

class CfgWeapons {
    // ACE / CBA
    class ACE_ItemCore;
    class CBA_MiscItem_ItemInfo;

    // A grapple hook round for the ARC wrist launcher (see WristRockets/config.cpp). Fires the 40mm grapple shell
    // straight from the wrist, tracked like the 40mm one
    class solar_60th_WristGrapple_Ammo: ACE_ItemCore {
        scope = 2;
        scopeArsenal = 2;
        author = "Caleb";
        displayName = "[60th] Wrist Grapple Hook";
        descriptionShort = "A grapple hook for the ARC wrist launcher. Fire it at a ledge and it hangs a rope you can climb. Load it through ACE self-interaction or swap to it with the reload key.";
        class ItemInfo: CBA_MiscItem_ItemInfo {
            mass = 8;
        };
        solar_60th_wristRocket_round = 1;
        solar_60th_wristRocket_projectile = "solar_60th_G_40mm_Grapple";
        solar_60th_wristRocket_speed = 80;
        solar_60th_wristRocket_onFired = "solar_60th_fnc_grappleTrack";
        solar_60th_wristRocket_name = "Grapple hook";
        solar_60th_wristRocket_hudName = "GRP";
    };
};

class CfgMagazines {
    // Vanilla
    class 1Rnd_HE_Grenade_shell;

    class solar_60th_1Rnd_Grapple_shell: 1Rnd_HE_Grenade_shell {
        author = "Caleb";
        displayName = "[60th] 1Rnd Grapple Hook";
        displayNameShort = "Grapple Hook";
        descriptionShort = "A 40mm grapple hook. Fire it at a ledge and it hangs a rope you can climb.";
        ammo = "solar_60th_G_40mm_Grapple";
        mass = 6;
    };
};

// Every 60th GL rifle loads from solar_60th_GL_Magwell, UGL_40x36 covers vanilla compatible launchers
class CfgMagazineWells {
    class solar_60th_GL_Magwell {
        solar_60th_Grapple[] = {"solar_60th_1Rnd_Grapple_shell"};
    };
    class UGL_40x36 {
        solar_60th_Grapple[] = {"solar_60th_1Rnd_Grapple_shell"};
    };
};

class CfgVehicles {
    class Man;
    class CAManBase: Man {
        class ACE_SelfActions {
            // Next to Load Wrist Rocket, swaps out a loaded rocket
            class ACE_Equipment {
                class solar_60th_WristGrapple_Load {
                    displayName = "Load Wrist Grapple Hook";
                    condition = "[_player] call solar_60th_fnc_hasWristRocket && {'solar_60th_WristGrapple_Ammo' in (items _player)} && {!(_player getVariable ['solar_60th_wristRocket_loaded', false]) || {_player getVariable ['solar_60th_wristRocket_round', 'solar_60th_WristRocket_Ammo'] != 'solar_60th_WristGrapple_Ammo'}}";
                    statement = "[_player, 'solar_60th_WristGrapple_Ammo'] call solar_60th_fnc_wristRocketLoad";
                    exceptions[] = {"isNotInside", "isNotSitting"};
                };
            };
            class solar_60th_Grapple_ClimbUp {
                displayName = "Climb Grapple Rope";
                icon = "\A3\ui_f\data\igui\cfg\actions\ladderup_ca.paa";
                condition = "isNull objectParent _player && {isNull (_player getVariable ['solar_60th_grapple_climbing', objNull])} && {!isNull ([_player, false] call solar_60th_fnc_grappleNearestRope)}";
                statement = "[_player, [_player, false] call solar_60th_fnc_grappleNearestRope, false] call solar_60th_fnc_grappleClimb";
                exceptions[] = {"isNotSitting"};
            };
            class solar_60th_Grapple_ClimbDown {
                displayName = "Climb Down Grapple Rope";
                icon = "\A3\ui_f\data\igui\cfg\actions\ladderdown_ca.paa";
                condition = "isNull objectParent _player && {isNull (_player getVariable ['solar_60th_grapple_climbing', objNull])} && {!isNull ([_player, true] call solar_60th_fnc_grappleNearestRope)}";
                statement = "[_player, [_player, true] call solar_60th_fnc_grappleNearestRope, true] call solar_60th_fnc_grappleClimb";
                exceptions[] = {"isNotSitting"};
            };
            // Same as pressing V on the rope. On the ladder exception list, the climb plays ladder animations
            class solar_60th_Grapple_LetGo {
                displayName = "Let Go of Rope";
                condition = "!isNull (_player getVariable ['solar_60th_grapple_climbing', objNull])";
                statement = "_player setVariable ['solar_60th_grapple_letGo', true]";
                exceptions[] = {"isNotOnLadder", "isNotSitting"};
            };
            class solar_60th_Grapple_Remove {
                displayName = "Pull Down Grapple Rope";
                condition = "isNull objectParent _player && {isNull (_player getVariable ['solar_60th_grapple_climbing', objNull])} && {private _rope = [_player, false] call solar_60th_fnc_grappleNearestRope; if (isNull _rope) then {_rope = [_player, true] call solar_60th_fnc_grappleNearestRope}; !isNull _rope}";
                statement = "private _rope = [_player, false] call solar_60th_fnc_grappleNearestRope; if (isNull _rope) then {_rope = [_player, true] call solar_60th_fnc_grappleNearestRope}; [_rope] remoteExecCall ['solar_60th_fnc_grappleRemoveRope', 2]";
                exceptions[] = {"isNotSitting"};
            };
        };
    };
};
