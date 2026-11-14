/*
 * Starts the 60th HUD loops and registers its keybinds. Runs on postInit.
 * The keybinds have no default key, players can bind them under Controls > Addon Options > 60th Solar Detachment.
 */
if (!hasInterface) exitWith {};

solar_60th_hud_hidden = false;
solar_60th_hud_nextUpdate = 0;
solar_60th_hud_frame = createHashMap;
solar_60th_hud_camTarget = objNull;
solar_60th_hud_camTargetUID = ""; // the watched player's ID, to find them again after they respawn
solar_60th_hud_camViewMode = 0;
solar_60th_hud_camStatus = "NO FEED";
solar_60th_hud_cam = [];
solar_60th_hud_notifySeen = createHashMap; // Notifications panel: key -> [status, when it last changed]
solar_60th_hud_tx = createHashMap; // Status panel: "SR" / "LR" -> on the additional channel, while that radio is keyed
solar_60th_hud_rx = createHashMap; // Status panel: "<netId> SR/LR" -> [unit, frequency, radio code, range], while they transmit

// TFAR push to talk: the Status panel lights the radio's row while you transmit, in place of TFAR's own hint.
// Everyone else is told the frequency, so their row on that frequency lights up as RX
["TFAR_event_OnTangent", {
    params ["_unit", "_radio", "_type", "_additional", "_start"];
    private _lr = _type == 1;
    private _key = ["SR", "LR"] select _lr;
    if (_start) then {solar_60th_hud_tx set [_key, _additional]} else {solar_60th_hud_tx deleteAt _key};
    solar_60th_hud_nextUpdate = 0; // refresh straight away

    // The channel actually keyed (TFAR channels are 0 based, getChannelFrequency is 1 based), its encryption code and
    // how far it reaches
    private _channel = if (_lr) then {
        _radio call ([TFAR_fnc_getLrChannel, TFAR_fnc_getAdditionalLrChannel] select _additional)
    } else {
        _radio call ([TFAR_fnc_getSwChannel, TFAR_fnc_getAdditionalSwChannel] select _additional)
    };
    private _frequency = [_radio, _channel + 1] call TFAR_fnc_getChannelFrequency;
    private _code = _radio call ([TFAR_fnc_getSwRadioCode, TFAR_fnc_getLrRadioCode] select _lr);
    private _range = if (_lr) then {
        [_radio select 0, "tf_range"] call TFAR_fnc_getLrRadioProperty
    } else {
        getNumber (configFile >> "CfgWeapons" >> _radio >> "tf_range")
    };
    // 0: unknown, the receiving end skips the range check
    _range = if (_range isEqualType 0) then {_range * (call TFAR_fnc_getTransmittingDistanceMultiplicator)} else {0};
    ["solar_60th_hud_radioTx", [_unit, _key, _frequency, _code, _range, _start]] call CBA_fnc_remoteEvent;
}] call CBA_fnc_addEventHandler;

// Someone else keyed or released a radio
["solar_60th_hud_radioTx", {
    params ["_unit", "_type", "_frequency", "_code", "_range", "_start"];
    private _key = format ["%1 %2", netId _unit, _type];
    if (_start) then {
        solar_60th_hud_rx set [_key, [_unit, _frequency, _code, _range]];
    } else {
        solar_60th_hud_rx deleteAt _key;
    };
    solar_60th_hud_nextUpdate = 0;
}] call CBA_fnc_addEventHandler;

[
    "60th Solar Detachment",
    "solar_60th_hud_toggle",
    ["Toggle HUD", "Shows or hides the 60th HUD (compass, squad radar, weapon panel, camera feed)"],
    {
        solar_60th_hud_hidden = !solar_60th_hud_hidden;
        solar_60th_hud_nextUpdate = 0; // refresh straight away
        true
    },
    ""
] call CBA_fnc_addKeybind;

[
    "60th Solar Detachment",
    "solar_60th_hud_cams",
    ["Squad Cameras", "Pick a squad member to watch their helmet cam, with a live preview. Close it to keep their feed on your HUD. Press again to close"],
    {
        call solar_60th_fnc_hudCamOpen
    },
    ""
] call CBA_fnc_addKeybind;

// Every frame: the panels refresh 5 times a second, the compass and radar blips every frame
[{
    if (diag_tickTime >= solar_60th_hud_nextUpdate) then {
        solar_60th_hud_nextUpdate = diag_tickTime + 0.2;
        call solar_60th_fnc_hudUpdate;
    };
    call solar_60th_fnc_hudFrame;
}, 0] call CBA_fnc_addPerFrameHandler;
