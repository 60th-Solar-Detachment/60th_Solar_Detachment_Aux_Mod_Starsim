/*
 * The Notifications panel ([NTF-SYS] STATUS): radio channels, the wrist launcher and the helmet's
 * solar_60th_hud_notify[] rows. Also uses _radarPos (from solar_60th_fnc_hudRadar) to sit on the radar.
 *
 * Runs inside fn_hudUpdate (call) and uses the locals it sets up: _unit, _controls, the colours, sizes, _frame,
 * _squad and the _fnc_ panel helpers.
 */
// Set by fn_hudUpdate
#pragma hemtt ignore_variables ["_accent", "_aspect", "_controls", "_gap", "_headerHex", "_pad", "_pulse", "_radarPos", "_s", "_screenMargin", "_stripW", "_tabH", "_tabW", "_textHex", "_unit", "_warningHex", "_fnc_footer", "_fnc_frame", "_fnc_hex", "_fnc_hide", "_fnc_setBox", "_fnc_setText", "_fnc_tab"]
// Notifications
//   [NTF-SYS] STATUS
//   | SR ............. CH 1  45.3 MHZ  ALT 3
//   | LR ................. CH 2  52.1 MHZ
//   | AIRBORNE ................ [G][Y][R][B]
// Every HUD helmet gets the SR and LR rows (TFAR): your active radio's channel, frequency and additional channel, or
// NO RADIO. While you transmit the row goes the TX colour and pulses with TX (or TX ALT), standing in for TFAR's
// transmitting hint. While someone else transmits on its channel it pulses in the RX colour with RX (or RX ALT). Then a row per entry in the helmet's solar_60th_hud_notify[], each with a meter of the four states (green,
// yellow, red, black) with the one in effect lit, outlined and glowing. Every row has a stripe down its left edge, in
// its status colour or the accent for radios. Black is drawn charcoal with a white outline so it shows on the dark
// panel. A row flashes for 10 seconds after it changes. Sits on top of the radar, at the radar's width, until it's
// moved in the layout editor
if (solar_60th_hud_notifications) then {
    // [key, label, status 0 green / 1 yellow / 2 red / 3 black, or -1 for a readout row, readout, readout is off,
    //  signal: "", TX / TX ALT (you're transmitting) or RX / RX ALT (someone else is)]
    private _rows = [];

    // Radios: channels are 0 based in TFAR, shown 1 based like the radio screens
    if (!isNil "TFAR_fnc_activeSwRadio") then {
        // CH <n>  <frequency> MHZ, plus ALT <n>  <frequency> when an additional channel is set
        private _fnc_channel = {
            params ["_radio", "_channel", ["_frequency", ""], ["_additional", -1]];
            private _text = format [
                "<t font='PuristaBold' color='%1'>CH %2</t><t font='PuristaMedium' color='%3'>  %4 MHZ</t>",
                _textHex, _channel + 1, _headerHex, _frequency
            ];
            if (_additional isEqualType 0 && {_additional >= 0}) then {
                _text = _text + format [
                    "<t font='PuristaMedium' color='%1'>  ALT %2</t><t font='PuristaMedium' color='%3'>  %4</t>",
                    _accent call _fnc_hex, _additional + 1, _headerHex, [_radio, _additional + 1] call TFAR_fnc_getChannelFrequency
                ];
            };
            _text
        };
        private _none = format ["<t font='PuristaMedium' color='%1'>NO RADIO</t>", _headerHex];
        // Who else is transmitting: drop anyone who has gone (left, died) without releasing
        {
            if (!alive (_y select 0)) then {solar_60th_hud_rx deleteAt _x};
        } forEach +solar_60th_hud_rx;

        // The row's signal tag: TX (or TX ALT on the additional channel) while you have that radio keyed, otherwise RX
        // (or RX ALT) while someone else in range is transmitting on its channel or additional channel with its code
        private _fnc_signal = {
            params ["_key", "_radio", "_channel", "_additional", "_code"];
            if (_key in solar_60th_hud_tx) exitWith {["TX", "TX ALT"] select (solar_60th_hud_tx get _key)};
            private _frequency = [_radio, _channel + 1] call TFAR_fnc_getChannelFrequency;
            private _altFrequency = "";
            if (_additional isEqualType 0 && {_additional >= 0}) then {
                _altFrequency = [_radio, _additional + 1] call TFAR_fnc_getChannelFrequency;
            };
            private _main = false;
            private _alt = false;
            {
                _y params ["_speaker", "_txFrequency", "_txCode", "_range"];
                if (_speaker != _unit && {_txCode == _code} && {_range <= 0 || {_unit distance _speaker <= _range}}) then {
                    if (_txFrequency == _frequency) then {_main = true};
                    if (_txFrequency == _altFrequency) then {_alt = true};
                };
            } forEach solar_60th_hud_rx;
            switch (true) do {
                case (_main): {"RX"};
                case (_alt): {"RX ALT"};
                default {""};
            }
        };

        // Active SR: a radio classname, "" without one
        private _sr = "";
        if (call TFAR_fnc_haveSWRadio) then {
            _sr = [call TFAR_fnc_activeSwRadio] param [0, "", [""]];
        };
        if (_sr == "") then {
            _rows pushBack ["radioSR", "SR", -1, _none, true, ""];
        } else {
            private _channel = _sr call TFAR_fnc_getSwChannel;
            private _additional = _sr call TFAR_fnc_getAdditionalSwChannel;
            _rows pushBack ["radioSR", "SR", -1, [_sr, _channel, _sr call TFAR_fnc_getSwFrequency, _additional] call _fnc_channel, false,
                ["SR", _sr, _channel, _additional, _sr call TFAR_fnc_getSwRadioCode] call _fnc_signal];
        };

        // Active LR: [radio object, radio ID], [] without one
        private _lr = [];
        if (call TFAR_fnc_haveLRRadio) then {
            _lr = [call TFAR_fnc_activeLrRadio] param [0, [], [[]]];
        };
        if !(_lr isEqualTypeArray [objNull, ""]) then {
            _rows pushBack ["radioLR", "LR", -1, _none, true, ""];
        } else {
            private _channel = _lr call TFAR_fnc_getLrChannel;
            private _additional = _lr call TFAR_fnc_getAdditionalLrChannel;
            _rows pushBack ["radioLR", "LR", -1, [_lr, _channel, _lr call TFAR_fnc_getLrFrequency, _additional] call _fnc_channel, false,
                ["LR", _lr, _channel, _additional, _lr call TFAR_fnc_getLrRadioCode] call _fnc_signal];
        };
    };

    // Wrist launcher, while wearing the ARC vest: labelled with the round in it (RKT, GRP), READY or EMPTY, the spares
    // of that round carried and the fire key, or the reload key while empty with any round to load. Greyed out while
    // empty
    if ([_unit] call solar_60th_fnc_hasWristRocket) then {
        private _loaded = _unit getVariable ["solar_60th_wristRocket_loaded", false];
        private _round = _unit getVariable ["solar_60th_wristRocket_round", "solar_60th_WristRocket_Ammo"];
        private _items = items _unit;
        private _spare = {_x == _round} count _items;
        private _value = format [
            "<t font='PuristaBold' color='%1'>%2</t><t font='PuristaMedium' color='%3'>  +%4</t>",
            [_warningHex, _textHex] select _loaded, ["EMPTY", "READY"] select _loaded, _headerHex, _spare
        ];
        private _canLoad = !_loaded && {(call solar_60th_fnc_wristRocketRounds) findIf {_x in _items} >= 0};
        private _action = ["solar_60th_wristRocket_fire", "solar_60th_wristRocket_reload"] select _canLoad;
        private _key = ["60th Solar Detachment", _action] call solar_60th_fnc_uiKeyName;
        if (_key != "") then {
            _value = _value + format ["<t font='PuristaMedium' color='%1'>  [%2]</t>", _accent call _fnc_hex, toUpper _key];
        };
        _rows pushBack ["wristRocket", getText (configFile >> "CfgWeapons" >> _round >> "solar_60th_wristRocket_hudName"), -1, _value, !_loaded, ""];
    };

    {
        switch (toLower _x) do {
            // Set on the Squad Lead Panel: [condition, set by, time], green until someone sets it
            case "airborne": {
                private _condition = (missionNamespace getVariable ["solar_60th_airborne_condition", [0]]) select 0;
                _rows pushBack ["airborne", "AIRBORNE", (round _condition max 0) min 3, "", false, ""];
            };
        };
    } forEach getArray (configFile >> "CfgWeapons" >> headgear _unit >> "solar_60th_hud_notify");
    _rows = _rows select [0, count (_controls get "notifyLabels")];

    // When each row last changed. The first look doesn't count as a change
    {
        _x params ["_key", "", "_status", "_value"];
        private _seen = solar_60th_hud_notifySeen getOrDefault [_key, [[_status, _value], -1e9]];
        if ((_seen select 0) isNotEqualTo [_status, _value]) then {_seen = [[_status, _value], diag_tickTime]};
        solar_60th_hud_notifySeen set [_key, _seen];
        _x pushBack (diag_tickTime - (_seen select 1) < 10);
    } forEach _rows;

    // Still at its default spot (the layout editor saves every element once it's been opened, moved or not): sit on
    // the radar. Moved: its top left at the editor position
    ("solar_60th_hud_notify_grid" call solar_60th_fnc_hudLayout) params ["_posX", "_posY"];
    private _default = solar_60th_hud_layoutDefaults get "solar_60th_hud_notify_grid";
    private _moved = abs (_posX - (_default select 0)) > 0.001 || {abs (_posY - (_default select 1)) > 0.001};
    private _onRadar = _radarPos isNotEqualTo [] && {!_moved};
    private _w = _stripW + 2 * _pad + 0.11 * safeZoneW * _s;
    if (_onRadar) then {
        _posX = _radarPos select 0;
        _w = _radarPos select 2;
    };
    _posX = _posX min (safeZoneX + safeZoneW - _w - _screenMargin);
    private _innerW = _w - _stripW - 2 * _pad;

    private _cellW = 0.011 * _s;
    private _cellH = _cellW * _aspect * 1.25;
    private _cellGap = 3 * pixelW;
    private _meterW = 4 * _cellW + 3 * _cellGap;
    private _edgeW = 3 * pixelW;
    private _rowPad = 0.003 * _s;
    // Black's own colour doesn't show on the panel: charcoal fill, white outline
    private _charcoal = [0.17, 0.17, 0.17];
    private _white = [0.95, 0.95, 0.95];

    // Lays the panel out with its top left at a point, returns its height
    private _fnc_layout = {
        params ["_left", "_top"];
        private _innerX = _left + _stripW + _pad;
        private _y = _top + _pad;

        // Header: NTF-SYS tab, then the title
        ["notify", _innerX, _y, "NTF-SYS"] call _fnc_tab;
        private _titleCtrl = _controls get "notifyTitle";
        private _titleX = _innerX + _tabW + _gap;
        private _titleW = _innerW - _tabW - _gap;
        private _titleH = [
            _titleCtrl, format ["<t size='%1' font='PuristaMedium' color='%2'>STATUS</t>", _s * 0.85, _headerHex], _titleX, _y, _titleW
        ] call _fnc_setText;
        private _rowH = _titleH max _tabH;
        _titleCtrl ctrlSetPosition [_titleX, _y + (_rowH - _titleH) / 2, _titleW, _titleH];
        _titleCtrl ctrlCommit 0;
        _y = _y + _rowH + _gap;

        private _bands = _controls get "notifyBands";
        private _edges = _controls get "notifyEdges";
        private _labels = _controls get "notifyLabels";
        private _values = _controls get "notifyValues";
        private _glows = _controls get "notifyGlows";
        private _borders = _controls get "notifyBorders";
        private _fills = _controls get "notifyFills";
        {
            _x params ["_key", "_label", "_status", "_value", "_off", "_signal", "_changed"];
            private _row = _forEachIndex;
            private _readout = _status < 0;
            private _black = _status == 3;
            // On air: TX and RX in their own colours (addon options)
            private _live = _signal != "";
            private _signalColor = [solar_60th_hud_colorRX, solar_60th_hud_colorTX] select ((_signal select [0, 2]) == "TX");
            private _signalHex = _signalColor call _fnc_hex;
            private _color = switch (true) do {
                case (_live): {_signalColor select [0, 3]};
                case (_off): {[0.5, 0.5, 0.5]};
                case (_readout): {_accent select [0, 3]};
                case (_black): {_white};
                default {_status call solar_60th_fnc_hudStatusColor};
            };

            // Label, clear of the edge stripe and the meter (or the readout, which takes the rest of the row)
            private _labelCtrl = _labels select _row;
            private _labelX = _innerX + _edgeW + 1.5 * _gap;
            private _labelW = [_innerW - (_labelX - _innerX) - _meterW - 2 * _gap, 0.05 * _s] select _readout;
            private _labelH = [
                _labelCtrl, format [
                    "<t size='%1' font='PuristaBold' color='%2'>%3</t>", _s * 0.75, [_textHex, _signalHex] select _live, _label
                ], _labelX, _y, _labelW
            ] call _fnc_setText;

            // Readout: the value right aligned where the meter would be, the signal tag in front of it while on air
            private _valueCtrl = _values select _row;
            private _valueX = _labelX + _labelW + _gap;
            private _valueW = _innerX + _innerW - _valueX - 3 * pixelW;
            private _valueH = 0;
            if (_readout) then {
                private _signalTag = "";
                if (_live) then {
                    _signalTag = format ["<t font='PuristaBold' color='%1'>%2  </t>", [_textHex, _signalHex] select _pulse, _signal];
                };
                _valueH = [
                    _valueCtrl, format ["<t size='%1' align='right'>%2%3</t>", _s * 0.7, _signalTag, _value], _valueX, _y, _valueW
                ] call _fnc_setText;
            };

            private _lineH = (_labelH max _valueH max (_cellH + 4 * pixelH)) + 2 * _rowPad;
            _labelCtrl ctrlSetPosition [_labelX, _y + (_lineH - _labelH) / 2, _labelW, _labelH];
            _labelCtrl ctrlCommit 0;

            // Row tint and edge stripe in the row's colour. Flashes after a change, pulses strong while on air
            private _tint = [0.08, [0.12, 0.35] select _pulse] select _changed;
            if (_live) then {_tint = [0.22, 0.4] select _pulse};
            if (_black || _off) then {_tint = _tint * 0.6};
            [_bands select _row, _color + [_tint], [_innerX, _y, _innerW, _lineH]] call _fnc_setBox;
            [_edges select _row, _color + [1], [_innerX, _y, _edgeW, _lineH]] call _fnc_setBox;

            if (_readout) then {
                _valueCtrl ctrlSetPosition [_valueX, _y + (_lineH - _valueH) / 2, _valueW, _valueH];
                _valueCtrl ctrlCommit 0;
                (_glows select _row) ctrlShow false;
                {_x ctrlShow false} forEach ((_borders select [_row * 4, 4]) + (_fills select [_row * 4, 4]));
            } else {
                _valueCtrl ctrlShow false;

                // Meter: one cell per state. The one in effect is solid, outlined and glows; the rest are dim
                private _meterX = _innerX + _innerW - _meterW - 3 * pixelW;
                private _cellY = _y + (_lineH - _cellH) / 2;
                for "_cell" from 0 to 3 do {
                    private _index = _row * 4 + _cell;
                    private _cellX = _meterX + _cell * (_cellW + _cellGap);
                    private _cellColor = _cell call solar_60th_fnc_hudStatusColor;
                    if (_cell == _status) then {
                        private _fill = [_cellColor, _charcoal] select _black;
                        private _outline = [_cellColor apply {_x + (1 - _x) * 0.5}, _white] select _black;
                        private _glowAlpha = [0.3, [0.3, 0.6] select _pulse] select _changed;
                        [_glows select _row, _outline + [_glowAlpha], [_cellX - 5 * pixelW, _cellY - 5 * pixelH, _cellW + 10 * pixelW, _cellH + 10 * pixelH]] call _fnc_setBox;
                        [_borders select _index, _outline + [1], [_cellX - 2 * pixelW, _cellY - 2 * pixelH, _cellW + 4 * pixelW, _cellH + 4 * pixelH]] call _fnc_setBox;
                        [_fills select _index, _fill + [1], [_cellX, _cellY, _cellW, _cellH]] call _fnc_setBox;
                    } else {
                        [_borders select _index, [1, 1, 1, 0.12], [_cellX - pixelW, _cellY - pixelH, _cellW + 2 * pixelW, _cellH + 2 * pixelH]] call _fnc_setBox;
                        [_fills select _index, [_cellColor + [0.25], [0.4, 0.4, 0.4, 0.35]] select (_cell == 3), [_cellX, _cellY, _cellW, _cellH]] call _fnc_setBox;
                    };
                };
            };
            _y = _y + _lineH + _gap;
        } forEach _rows;

        // Rows not in use
        for "_row" from count _rows to count _labels - 1 do {
            {_x ctrlShow false} forEach [_bands select _row, _edges select _row, _labels select _row, _values select _row, _glows select _row];
            {_x ctrlShow false} forEach ((_borders select [_row * 4, 4]) + (_fills select [_row * 4, 4]));
        };

        _y = _y + (["notify", _innerX, _y, _innerW, "STATUS"] call _fnc_footer);
        _y + _pad - _top
    };

    // Nothing to show without TFAR or the ARC vest, on a helmet with no solar_60th_hud_notify[]
    if (_rows isEqualTo []) then {
        "notify" call _fnc_hide;
    } else {
        private _h = [_posX, _posY] call _fnc_layout;
        if (_onRadar) then {
            _posY = (_radarPos select 1) - _gap - _h;
            [_posX, _posY] call _fnc_layout;
        };
        ["notify", _posX, _posY, _w, _h] call _fnc_frame;
    };
} else {
    "notify" call _fnc_hide;
};
