class CfgPatches {
    class solar_60th_uniform_Radios_LRDialog {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"tfar_core", "tfar_backpacks", "JLTS_radios"};
        skipWhenMissingDependencies = 1;
    };
};

// Fixes JLTS's clone LR programmer, the radio screen on our LR backpacks and WPS's (tf_dialog in <Role>\Backpack).
// JLTS wrote it for TFAR 0.9: its buttons call TFAR with the radio split in two ([object, id, channel]) and the Enter
// and Clear buttons use TFAR macros that were never filled in, so nothing on it works with TFAR 1.0. JLTS also loads
// before TFAR, so its buttons were built on empty classes. This loads after both and rebuilds every button on TFAR's
// classes with TFAR 1.0's calls, copied from TFAR's own RT-1523G (rt1523g_radio_dialog). Layout and look stay JLTS's
class RscBackPicture;
class RscEditLCD;
class HiddenButton;

class JLTS_clone_lr_programmer_radio_dialog {
    onUnload = "['OnRadioOpen', [player, TF_lr_dialog_radio, true, 'JLTS_clone_lr_programmer_radio_dialog', false]] call TFAR_fnc_fireEventHandlers;";

    class background: RscBackPicture {};
    class edit: RscEditLCD {};
    class channel_edit: RscEditLCD {};

    class clear: HiddenButton {
        action = "ctrlSetText [1410, '']; ctrlSetFocus ((findDisplay 1666) displayCtrl 1410);";
    };
    class enter: HiddenButton {
        onButtonClick = "[((ctrlParent (_this select 0))) displayCtrl 1410] call TFAR_backpacks_fnc_onButtonClick_Enter;";
        action = "";
    };
    class channel01: HiddenButton {
        action = "[TF_lr_dialog_radio, 0] call TFAR_fnc_setLrChannel; call TFAR_fnc_updateLRDialogToChannel; [TF_lr_dialog_radio, true] call TFAR_fnc_showRadioInfo;";
    };
    class channel02: HiddenButton {
        action = "[TF_lr_dialog_radio, 1] call TFAR_fnc_setLrChannel; call TFAR_fnc_updateLRDialogToChannel; [TF_lr_dialog_radio, true] call TFAR_fnc_showRadioInfo;";
    };
    class channel03: HiddenButton {
        action = "[TF_lr_dialog_radio, 2] call TFAR_fnc_setLrChannel; call TFAR_fnc_updateLRDialogToChannel; [TF_lr_dialog_radio, true] call TFAR_fnc_showRadioInfo;";
    };
    class channel04: HiddenButton {
        action = "[TF_lr_dialog_radio, 3] call TFAR_fnc_setLrChannel; call TFAR_fnc_updateLRDialogToChannel; [TF_lr_dialog_radio, true] call TFAR_fnc_showRadioInfo;";
    };
    class channel05: HiddenButton {
        action = "[TF_lr_dialog_radio, 4] call TFAR_fnc_setLrChannel; call TFAR_fnc_updateLRDialogToChannel; [TF_lr_dialog_radio, true] call TFAR_fnc_showRadioInfo;";
    };
    class channel06: HiddenButton {
        action = "[TF_lr_dialog_radio, 5] call TFAR_fnc_setLrChannel; call TFAR_fnc_updateLRDialogToChannel; [TF_lr_dialog_radio, true] call TFAR_fnc_showRadioInfo;";
    };
    class channel07: HiddenButton {
        action = "[TF_lr_dialog_radio, 6] call TFAR_fnc_setLrChannel; call TFAR_fnc_updateLRDialogToChannel; [TF_lr_dialog_radio, true] call TFAR_fnc_showRadioInfo;";
    };
    class channel08: HiddenButton {
        action = "[TF_lr_dialog_radio, 7] call TFAR_fnc_setLrChannel; call TFAR_fnc_updateLRDialogToChannel; [TF_lr_dialog_radio, true] call TFAR_fnc_showRadioInfo;";
    };
    class channel09: HiddenButton {
        action = "[TF_lr_dialog_radio, 8] call TFAR_fnc_setLrChannel; call TFAR_fnc_updateLRDialogToChannel; [TF_lr_dialog_radio, true] call TFAR_fnc_showRadioInfo;";
    };
    class increase_volume: HiddenButton {
        action = "[1, true] call TFAR_fnc_setVolumeViaDialog;";
    };
    class decrease_volume: HiddenButton {
        action = "[0, true] call TFAR_fnc_setVolumeViaDialog;";
    };
    class stereo: HiddenButton {
        action = "[TF_lr_dialog_radio, ((TF_lr_dialog_radio call TFAR_fnc_getCurrentLrStereo) + 1) mod 3] call TFAR_fnc_setLrStereo; [TF_lr_dialog_radio] call TFAR_fnc_showRadioVolume;";
    };
    class additional: HiddenButton {
        action = "[TF_lr_dialog_radio, TF_lr_dialog_radio call TFAR_fnc_getLrChannel] call TFAR_fnc_setAdditionalLrChannel; call TFAR_fnc_updateLRDialogToChannel; [TF_lr_dialog_radio, true] call TFAR_fnc_showRadioInfo;";
    };
    class speakers: HiddenButton {
        action = "TF_lr_dialog_radio call TFAR_fnc_setLrSpeakers; [TF_lr_dialog_radio] call TFAR_fnc_showRadioSpeakers;";
    };
};
