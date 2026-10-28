/*
 * Runs on every machine when someone gets on a grapple rope: the rope sounds for anyone within 15 m, and on other
 * machines, keeps the climber in their rope animation. Based on Advanced Urban Rappelling (Seth Duda, MIT, see
 * LICENSE_AUR.txt): a remote climber falls back to standing unless their simulation is paused and the _No_Actions
 * animation is put back.
 *
 * Arguments:
 * 0: Climber <OBJECT>
 * 1: Rappel device <OBJECT>
 * 2: Rappel anchor <OBJECT>
 */
if (!hasInterface) exitWith {};

params ["_unit", "_device", "_rappelAnchor"];

_this spawn {
    params ["_unit", "_device", "_rappelAnchor"];

    private _fnc_climbing = {!isNull (_unit getVariable ["solar_60th_grapple_climbing", objNull])};
    private _near = {(positionCameraToWorld [0, 0, 0]) distance _unit < 15};

    if (call _near) then {
        _unit say3D "solar_60th_Rope_Start";
        _device say3D "solar_60th_Rope_Loop";
    };

    // Whirr of the rope running out, each time the climber has moved on down
    [_unit, _device, _rappelAnchor, _fnc_climbing, _near] spawn {
        params ["_unit", "_device", "_rappelAnchor", "_fnc_climbing", "_near"];
        private _last = _device distance _rappelAnchor;
        while _fnc_climbing do {
            private _distance = _device distance _rappelAnchor;
            if (_distance > _last + 0.1 && _near) then {
                _unit say3D "solar_60th_Rope_Loop";
                sleep 0.2;
                _device say3D "solar_60th_Rope_Loop";
            };
            sleep 0.9;
            _last = _distance;
        };
        if (call _near) then {_unit say3D "solar_60th_Rope_End"};
    };

    if (local _unit) exitWith {};

    _unit enableSimulation false;
    while _fnc_climbing do {
        private _anim = _unit getVariable ["solar_60th_grapple_anim", ""];
        if (_anim != "" && {toLower animationState _unit != toLower _anim}) then {
            _unit switchMove _anim;
            _unit switchGesture "";
        };
        sleep 0.1;
    };
    _unit enableSimulation true;
    if (alive _unit && {!(_unit getVariable ["ACE_isUnconscious", false])}) then {_unit switchMove ""};
};
