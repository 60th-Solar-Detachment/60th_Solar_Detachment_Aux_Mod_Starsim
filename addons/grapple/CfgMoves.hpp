// Rope hanging animations, from Advanced Urban Rappelling by Seth Duda, animations by Mcruppert (MIT license, see
// LICENSE_AUR.txt). Renamed to solar_60th_Rope_* so they don't clash when AUR is loaded too.
// Aim / Idle are rifle up or lowered, *_Pistol the same with a pistol. The *_No_Actions copies are what other
// machines see (no input on them), *_Idling are the idle variants.
class CfgMovesBasic {
    class DefaultDie;
    class Actions {
        class RifleStandActions;
        class solar_60th_Rope_BaseActions: RifleStandActions {
            AdjustF = "";
            AdjustB = "";
            AdjustL = "";
            AdjustR = "";
            AdjustLF = "";
            AdjustLB = "";
            AdjustRB = "";
            AdjustRF = "";
            agonyStart = "";
            agonyStop = "";
            medicStop = "";
            medicStart = "";
            medicStartUp = "";
            medicStartRightSide = "";
            GestureAgonyCargo = "";
            grabCarry = "";
            grabCarried = "";
            grabDrag = "";
            grabDragged = "";
            carriedStill = "";
            released = "";
            releasedBad = "";
            Stop = "";
            StopRelaxed = "";
            TurnL = "";
            TurnR = "";
            TurnLRelaxed = "";
            TurnRRelaxed = "";
            ReloadMagazine = "";
            ReloadMGun = "";
            ReloadRPG = "ReloadRPG";
            ReloadMortar = "";
            WalkF = "";
            WalkLF = "";
            WalkRF = "";
            WalkL = "";
            WalkR = "";
            WalkLB = "";
            WalkRB = "";
            WalkB = "";
            PlayerWalkF = "";
            PlayerWalkLF = "";
            PlayerWalkRF = "";
            PlayerWalkL = "";
            PlayerWalkR = "";
            PlayerWalkLB = "";
            PlayerWalkRB = "";
            PlayerWalkB = "";
            SlowF = "";
            SlowLF = "";
            SlowRF = "";
            SlowL = "";
            SlowR = "";
            SlowLB = "";
            SlowRB = "";
            SlowB = "";
            PlayerSlowF = "";
            PlayerSlowLF = "";
            PlayerSlowRF = "";
            PlayerSlowL = "";
            PlayerSlowR = "";
            PlayerSlowLB = "";
            PlayerSlowRB = "";
            PlayerSlowB = "";
            FastF = "";
            FastLF = "";
            FastRF = "";
            FastL = "";
            FastR = "";
            FastLB = "";
            FastRB = "";
            FastB = "";
            TactF = "";
            TactLF = "";
            TactRF = "";
            TactL = "";
            TactR = "";
            TactLB = "";
            TactRB = "";
            TactB = "";
            PlayerTactF = "";
            PlayerTactLF = "";
            PlayerTactRF = "";
            PlayerTactL = "";
            PlayerTactR = "";
            PlayerTactLB = "";
            PlayerTactRB = "";
            PlayerTactB = "";
            EvasiveLeft = "";
            EvasiveRight = "";
            startSwim = "";
            surfaceSwim = "";
            bottomSwim = "";
            StopSwim = "";
            startDive = "";
            SurfaceDive = "";
            BottomDive = "";
            StopDive = "";
            Down = "";
            Up = "";
            PlayerStand = "";
            PlayerCrouch = "";
            PlayerProne = "";
            Lying = "";
            Stand = "";
            Combat = "";
            Crouch = "";
            CanNotMove = "";
            Civil = "";
            CivilLying = "";
            FireNotPossible = "";
            WeaponOn = "";
            WeaponOff = "";
            Default = "";
            JumpOff = "";
            StrokeFist = "";
            StrokeGun = "";
            SitDown = "";
            Salute = "";
            saluteOff = "";
            GetOver = "";
            Diary = "";
            Surrender = "";
            Gear = "";
            BinocOn = "";
            BinocOff = "";
            PutDown = "";
            PutDownEnd = "";
            Medic = "";
            MedicOther = "";
            Treated = "";
            LadderOnDown = "";
            LadderOnUp = "";
            LadderOff = "";
            LadderOffTop = "";
            LadderOffBottom = "";
            PrimaryWeapon = "";
            SecondaryWeapon = "";
            Binoculars = "";
            StartFreefall = "";
            FDStart = "";
            useFastMove = 0;
            stance = "ManStanceUndefined";
        };
        class solar_60th_Rope_Actions: solar_60th_Rope_BaseActions {
            upDegree = "ManPosCombat";
            stop = "solar_60th_Rope_Aim";
            stopRelaxed = "solar_60th_Rope_Aim";
            default = "solar_60th_Rope_Aim";
            Stand = "solar_60th_Rope_Idle";
            HandGunOn = "solar_60th_Rope_Aim_Pistol";
            PrimaryWeapon = "solar_60th_Rope_Aim";
            SecondaryWeapon = "";
            Binoculars = "";
            die = "solar_60th_Rope_Die";
            Unconscious = "solar_60th_Rope_Die";
            civil = "";
        };
        class solar_60th_Rope_DeadActions: solar_60th_Rope_BaseActions {
            stop = "solar_60th_Rope_Die";
            default = "solar_60th_Rope_Die";
            die = "solar_60th_Rope_Die";
            Unconscious = "solar_60th_Rope_Die";
        };
        class solar_60th_Rope_IdleActions: solar_60th_Rope_Actions {
            upDegree = "ManPosStand";
            stop = "solar_60th_Rope_Idle";
            stopRelaxed = "solar_60th_Rope_Idle";
            default = "solar_60th_Rope_Idle";
            Combat = "solar_60th_Rope_Aim";
            fireNotPossible = "solar_60th_Rope_Aim";
            PlayerStand = "solar_60th_Rope_Aim";
        };
        class solar_60th_Rope_PistolActions: solar_60th_Rope_Actions {
            upDegree = "ManPosHandGunStand";
            stop = "solar_60th_Rope_Aim_Pistol";
            stopRelaxed = "solar_60th_Rope_Aim_Pistol";
            default = "solar_60th_Rope_Aim_Pistol";
            throwGrenade[] = {"GestureThrowGrenadePistol", "Gesture"};
            Stand = "solar_60th_Rope_Idle_Pistol";
            die = "solar_60th_Rope_Die_Pistol";
            Unconscious = "solar_60th_Rope_Die_Pistol";
        };
        class solar_60th_Rope_IdlePistolActions: solar_60th_Rope_Actions {
            upDegree = "ManPosHandGunStand";
            stop = "solar_60th_Rope_Idle_Pistol";
            stopRelaxed = "solar_60th_Rope_Idle_Pistol";
            default = "solar_60th_Rope_Idle_Pistol";
            Combat = "solar_60th_Rope_Aim_Pistol";
            fireNotPossible = "solar_60th_Rope_Aim_Pistol";
            PlayerStand = "solar_60th_Rope_Aim_Pistol";
            die = "solar_60th_Rope_Die_Pistol";
            Unconscious = "solar_60th_Rope_Die_Pistol";
        };
    };
};
class CfgMovesMaleSdr: CfgMovesBasic {
    class States {
        class AmovPercMstpSrasWrflDnon;
        class AmovPercMstpSrasWpstDnon;
        class AmovPpneMstpSrasWrflDnon_AmovPpneMstpSrasWpstDnon;
        class AmovPpneMstpSrasWrflDnon_AmovPpneMstpSrasWpstDnon_end;
        class AmovPpneMstpSrasWpstDnon_AmovPpneMstpSrasWrflDnon;
        class AmovPpneMstpSrasWpstDnon_AmovPpneMstpSrasWrflDnon_end;
        class solar_60th_Rope_marksman: AmovPercMstpSrasWrflDnon {};
        class solar_60th_Rope_base: solar_60th_Rope_marksman {
            variantsPlayer[] = {};
            variantsAI[] = {};
            enableMissile = 0;
            enableBinocular = 0;
        };
        class solar_60th_Rope_baseRope: solar_60th_Rope_base {
            ignoreMinPlayTime[] = {"Unconscious"};
        };
        class solar_60th_Rope_baseIdle: solar_60th_Rope_base {
            weaponLowered = 1;
            enableOptics = 0;
            disableWeapons = 1;
            disableWeaponsLong = 1;
            variantsPlayer[] = {};
            variantsAI[] = {};
        };
        class solar_60th_Rope_basePistol: AmovPercMstpSrasWpstDnon {
            variantsPlayer[] = {};
            variantsAI[] = {};
            enableMissile = 0;
            enableBinocular = 0;
        };
        class solar_60th_Rope_baseIdlePistol: solar_60th_Rope_basePistol {
            weaponLowered = 1;
            enableOptics = 0;
            disableWeapons = 1;
            disableWeaponsLong = 1;
        };
        class solar_60th_Rope_Aim: solar_60th_Rope_baseRope {
            actions = "solar_60th_Rope_Actions";
            leftHandIKCurve[] = {1};
            minPlayTime = 0.1;
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_aim.rtm";
            speed = 100000;
            ConnectTo[] = {};
            InterpolateTo[] = {
                "solar_60th_Rope_Idle",
                0.1,
                "solar_60th_Rope_Aim_ToPistol",
                0.1,
                "solar_60th_Rope_Die",
                0.1
            };
            variantsAI[] = {"solar_60th_Rope_Aim_Idling", 1};
            variantsPlayer[] = {"solar_60th_Rope_Aim_Idling", 1};
        };
        class solar_60th_Rope_Aim_No_Actions: solar_60th_Rope_Aim {
            actions = "NoActions";
            variantsPlayer[] = {};
            variantsAI[] = {};
            ConnectTo[] = {};
            InterpolateTo[] = {};
        };
        class solar_60th_Rope_Aim_Idling: solar_60th_Rope_Aim {
            variantsPlayer[] = {};
            headBobStrength = 0;
            soundEnabled = 1;
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_aim1.rtm";
            speed = -8;
            ConnectTo[] = {"solar_60th_Rope_Aim", 0.1};
        };
        class solar_60th_Rope_Idle: solar_60th_Rope_baseIdle {
            actions = "solar_60th_Rope_IdleActions";
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_idle.rtm";
            speed = 100000;
            minPlayTime = 0.1;
            aiming = "aimingDefault";
            leftHandIKCurve[] = {0};
            InterpolateTo[] = {
                "solar_60th_Rope_Aim",
                0.1,
                "solar_60th_Rope_Aim_ToPistol",
                0.1,
                "solar_60th_Rope_Die",
                0.1
            };
            variantsAI[] = {"solar_60th_Rope_Idle_Idling", 1};
            variantsPlayer[] = {"solar_60th_Rope_Idle_Idling", 1};
        };
        class solar_60th_Rope_Idle_No_Actions: solar_60th_Rope_Idle {
            actions = "NoActions";
            variantsPlayer[] = {};
            variantsAI[] = {};
            ConnectTo[] = {};
            InterpolateTo[] = {};
        };
        class solar_60th_Rope_Idle_Idling: solar_60th_Rope_Idle {
            variantsPlayer[] = {};
            headBobStrength = 0;
            soundEnabled = 1;
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_idle1.rtm";
            speed = -10;
            ConnectTo[] = {"solar_60th_Rope_Idle", 0.1};
        };
        class solar_60th_Rope_Aim_Pistol: solar_60th_Rope_basePistol {
            actions = "solar_60th_Rope_PistolActions";
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_aimpistol.rtm";
            aiming = "aimingRifleSlingDefault";
            aimingBody = "aimingUpRifleSlingDefault";
            speed = 100000;
            variantsAI[] = {"solar_60th_Rope_Aim_Pistol_Idling", 1};
            variantsPlayer[] = {"solar_60th_Rope_Aim_Pistol_Idling", 1};
            ConnectTo[] = {};
            InterpolateTo[] = {
                "solar_60th_Rope_Aim_FromPistol",
                0.1,
                "solar_60th_Rope_Idle_Pistol",
                0.2,
                "solar_60th_Rope_Die_Pistol",
                0.5
            };
        };
        class solar_60th_Rope_Aim_Pistol_No_Actions: solar_60th_Rope_Aim_Pistol {
            actions = "NoActions";
            variantsPlayer[] = {};
            variantsAI[] = {};
            ConnectTo[] = {};
            InterpolateTo[] = {};
        };
        class solar_60th_Rope_Aim_Pistol_Idling: solar_60th_Rope_Aim_Pistol {
            variantsPlayer[] = {};
            headBobStrength = 0;
            soundEnabled = 1;
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_aimpistol1.rtm";
            speed = -8;
            ConnectTo[] = {"solar_60th_Rope_Aim_Pistol", 0.1};
        };
        class solar_60th_Rope_Idle_Pistol: solar_60th_Rope_baseIdlePistol {
            actions = "solar_60th_Rope_IdlePistolActions";
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_idlepistol.rtm";
            speed = 100000;
            aiming = "aimingRifleSlingDefault";
            aimingBody = "aimingUpRifleSlingDefault";
            InterpolateTo[] = {
                "solar_60th_Rope_Aim_Pistol",
                0.1,
                "solar_60th_Rope_Aim_FromPistol",
                0.1,
                "solar_60th_Rope_Die_Pistol",
                0.1
            };
            variantsAI[] = {"solar_60th_Rope_Idle_Pistol_Idling", 1};
            variantsPlayer[] = {"solar_60th_Rope_Idle_Pistol_Idling", 1};
        };
        class solar_60th_Rope_Idle_Pistol_No_Actions: solar_60th_Rope_Idle_Pistol {
            actions = "NoActions";
            variantsPlayer[] = {};
            variantsAI[] = {};
            ConnectTo[] = {};
            InterpolateTo[] = {};
        };
        class solar_60th_Rope_Idle_Pistol_Idling: solar_60th_Rope_Idle {
            variantsPlayer[] = {};
            headBobStrength = 0;
            soundEnabled = 1;
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_idlepistol1.rtm";
            speed = -10;
            ConnectTo[] = {"solar_60th_Rope_Idle_Pistol", 0.1};
        };
        class solar_60th_Rope_Aim_ToPistol: AmovPpneMstpSrasWrflDnon_AmovPpneMstpSrasWpstDnon {
            actions = "solar_60th_Rope_PistolActions";
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_aimtopistol.rtm";
            speed = 2;
            ConnectTo[] = {"solar_60th_Rope_Aim_ToPistol_End", 0.1};
            InterpolateTo[] = {};
        };
        class solar_60th_Rope_Aim_ToPistol_End: AmovPpneMstpSrasWrflDnon_AmovPpneMstpSrasWpstDnon_end {
            actions = "solar_60th_Rope_PistolActions";
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_aimtopistol_end.rtm";
            speed = 1.875;
            ConnectTo[] = {"solar_60th_Rope_Aim_Pistol", 0.1};
            InterpolateTo[] = {};
        };
        class solar_60th_Rope_Aim_FromPistol: AmovPpneMstpSrasWpstDnon_AmovPpneMstpSrasWrflDnon {
            actions = "solar_60th_Rope_PistolActions";
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_aimfrompistol.rtm";
            speed = 2.307692;
            ConnectTo[] = {"solar_60th_Rope_Aim_FromPistol_End", 0.1};
            InterpolateTo[] = {};
        };
        class solar_60th_Rope_Aim_FromPistol_End: AmovPpneMstpSrasWpstDnon_AmovPpneMstpSrasWrflDnon_end {
            actions = "solar_60th_Rope_Actions";
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_aimfrompistol_end.rtm";
            aiming = "aimingDefault";
            aimingBody = "aimingUpDefault";
            speed = 2;
            leftHandIKCurve[] = {0, 0, 0.5, 1};
            ConnectTo[] = {"solar_60th_Rope_Aim", 0.1};
            InterpolateTo[] = {};
        };
        class solar_60th_Rope_Die: DefaultDie {
            actions = "solar_60th_Rope_DeadActions";
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_die.rtm";
            speed = 1;
            looped = "false";
            terminal = 1;
            ragdoll = 1;
            ConnectTo[] = {"Unconscious", 0.1};
            InterpolateTo[] = {};
        };
        class solar_60th_Rope_Die_Pistol: solar_60th_Rope_Die {
            file = "\z\solar_60th\addons\grapple\anims\Rup_RopeFX_01_die.rtm";
            actions = "solar_60th_Rope_DeadActions";
            showHandGun = 1;
        };
    };
};
