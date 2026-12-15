/*
 * Gets the unit on a rope (top or bottom) and runs the climb locally. Movement is from AUR (Seth Duda, MIT,
 * see LICENSE_AUR.txt), you hang off the wall and can still shoot.
 *
 * W up, S down, A/D along the wall, hold+release sprint to push off, V or Let Go to drop.
 * Top puts you on the ledge, bottom puts you on the ground.
 * With no anchor (objNull) the ledge is passed in and the rope only exists while you're on it.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 * 1: Grapple anchor <OBJECT>, objNull to rappel from a ledge with no grapple rope
 * 2: From the top <BOOL>
 * 3: Ledge <ARRAY> (default: the anchor's), as fn_grappleFindLedge returns it
 */
params ["_unit", "_anchor", "_fromTop", ["_ledge", []]];

if (!local _unit) exitWith {};
private _hasAnchor = !isNull _anchor;
if (_hasAnchor) then {_ledge = _anchor getVariable ["solar_60th_grapple_ledge", []]};

_ledge params [["_edge", []], "_out", "", "_groundZ"];
if (_edge isEqualTo []) exitWith {};

// non-null while climbing, the anchor if there is one (server uses it)
_unit setVariable ["solar_60th_grapple_climbing", [_unit, _anchor] select _hasAnchor, true];
_unit setVariable ["solar_60th_grapple_letGo", false];

// edge to ground plus a bit
private _total = (_edge select 2) - _groundZ + 1;

// rope point (chest height). top: 1.5m out, swings in. bottom: just off the wall
private _start = if (_fromTop) then {
    _edge vectorAdd (_out vectorMultiply 1.5)
} else {
    private _p = _edge vectorAdd (_out vectorMultiply 0.8);
    [_p select 0, _p select 1, _groundZ + 1.6]
};

// hidden anchor + rappel device. ropes need a vehicle so the device is a static weapon, same as AUR
private _rappelAnchor = createVehicle ["Land_Can_V2_F", _edge, [], 0, "CAN_COLLIDE"];
_rappelAnchor hideObject true;
[_rappelAnchor, true] remoteExecCall ["hideObjectGlobal", 2];
_rappelAnchor enableSimulation false;
_rappelAnchor allowDamage false;
_rappelAnchor setPosASL _edge;

private _device = createVehicle ["B_static_AA_F", [0, 0, 0], [], 0, "CAN_COLLIDE"];
_device hideObject true;
[_device, true] remoteExecCall ["hideObjectGlobal", 2];
_device allowDamage false;
_device lock 2;
_device setPosWorld _start;

// top rope to the edge, bottom rope hangs below
private _topLength = (((_start distance _edge) - 1) max 1) min _total;
private _ropeTop = ropeCreate [_device, [0, 0.15, 0], _rappelAnchor, [0, 0, 0], _topLength];
private _ropeBottom = ropeCreate [_device, [-0.15, 0, 0], (_total - _topLength) max 0.5];
_ropeTop allowDamage false;
_ropeBottom allowDamage false;

// so the server can clean up if they disconnect mid climb
_unit setVariable ["solar_60th_grapple_rig", [_device, _rappelAnchor, _anchor], true];

// hide the grapple's rope while someone's on it
if (_hasAnchor) then {[_anchor] remoteExecCall ["solar_60th_fnc_grappleSetHanging", 2]};

_unit setPosWorld (_start vectorAdd [0, 0, -0.6]);
_unit setVectorDir (_out vectorMultiply -1);

// keep the rope anim playing when something else overrides it (weapon switch, falling).
// remote machines use _No_Actions (grappleRopeRemote)
private _fnc_anim = {
    params ["_unit"];
    private _anim = switch (true) do {
        case (currentWeapon _unit != "" && {currentWeapon _unit == handgunWeapon _unit}): {"solar_60th_Rope_Aim_Pistol"};
        case (currentWeapon _unit != "" && {currentWeapon _unit == primaryWeapon _unit}): {"solar_60th_Rope_Aim"};
        default {"solar_60th_Rope_Idle"};
    };
    _unit switchMove _anim;
    _unit setVariable ["solar_60th_grapple_anim", _anim + "_No_Actions", true];
};
[_unit] call _fnc_anim;
private _animHandler = _unit addEventHandler ["AnimChanged", {
    params ["_unit", "_anim"];
    if (isNull (_unit getVariable ["solar_60th_grapple_climbing", objNull])) exitWith {};
    if (!alive _unit || {_unit getVariable ["ACE_isUnconscious", false]}) exitWith {};
    _anim = toLower _anim;
    if (_anim find "solar_60th_rope_" < 0) then {
        [_unit] call (_unit getVariable ["solar_60th_grapple_fncAnim", {}]);
    } else {
        // keep remotes in sync when switching rope anims
        if (_anim in ["solar_60th_rope_aim", "solar_60th_rope_idle", "solar_60th_rope_aim_pistol", "solar_60th_rope_idle_pistol"]) then {
            _unit setVariable ["solar_60th_grapple_anim", _anim + "_no_actions", true];
        };
    };
}];
_unit setVariable ["solar_60th_grapple_fncAnim", _fnc_anim];

// sounds + remote anim, JIP too (cleared when the climb ends)
private _jipId = format ["solar_60th_grapple_%1", netId _unit];
[_unit, _device, _rappelAnchor] remoteExec ["solar_60th_fnc_grappleRopeRemote", 0, _jipId];

["On the rope<br/>W climb, S rappel, A/D walk the wall<br/>Hold Sprint to push off, V let go"] call ace_common_fnc_displayTextStructured;

private _state = createHashMapFromArray [
    ["unit", _unit], ["anchor", _anchor], ["hasAnchor", _hasAnchor], ["ledge", _ledge], ["edge", _edge], ["total", _total],
    ["rappelAnchor", _rappelAnchor], ["device", _device], ["ropeTop", _ropeTop], ["ropeBottom", _ropeBottom],
    ["animHandler", _animHandler], ["jipId", _jipId], ["lastTime", diag_tickTime], ["lastPos", _start], ["velocity", [0, 0, 0]],
    ["wallForce", [0, 0, 0]], ["sprintStart", 0]
];

[{
    params ["_state", "_handle"];

    private _unit = _state get "unit";
    private _edge = _state get "edge";
    private _total = _state get "total";
    private _device = _state get "device";
    private _ropeTop = _state get "ropeTop";
    private _ropeBottom = _state get "ropeBottom";

    private _finish = {
        params ["_where"];
        [_handle] call CBA_fnc_removePerFrameHandler;

        _unit removeEventHandler ["AnimChanged", _state get "animHandler"];
        _unit setVariable ["solar_60th_grapple_climbing", objNull, true];
        _unit setVariable ["solar_60th_grapple_anim", nil, true];
        _unit setVariable ["solar_60th_grapple_rig", nil, true];
        remoteExec ["", _state get "jipId"];
        ropeDestroy _ropeTop;
        ropeDestroy _ropeBottom;
        deleteVehicle (_state get "rappelAnchor");
        deleteVehicle _device;
        if (_state get "hasAnchor") then {[_state get "anchor"] remoteExecCall ["solar_60th_fnc_grappleSetHanging", 2]};

        if (!alive _unit || {_unit getVariable ["ACE_isUnconscious", false]}) exitWith {};
        _unit switchMove "";
        _unit setVelocity [0, 0, 0];
        if (_where == "drop") exitWith {};

        // onto the ledge, or the ground if within 5m (like AUR). no damage for a moment unless something else handles it
        private _landing = [];
        if (_where == "top") then {
            _landing = (_state get "ledge") select 2;
        } else {
            private _pos = getPosASL _unit;
            {
                private _obj = str (_x select 2);
                if (_obj find " t_" < 0 && {_obj find " b_" < 0}) exitWith {_landing = _x select 0};
            } forEach lineIntersectsSurfaces [_pos, _pos vectorAdd [0, 0, -5], _unit, objNull, true, 10];
        };
        if (_landing isEqualTo []) exitWith {};
        if (isDamageAllowed _unit) then {
            _unit allowDamage false;
            [{_this allowDamage true}, _unit, 2] call CBA_fnc_waitAndExecute;
        };
        _unit setPosASL _landing;
    };

    if (!alive _unit || {!isNull objectParent _unit} || {_unit getVariable ["ACE_isUnconscious", false]} || {(_state get "hasAnchor") && {isNull (_state get "anchor")}}) exitWith {
        ["drop"] call _finish;
    };
    if (_unit getVariable ["solar_60th_grapple_letGo", false] || {inputAction "GetOver" > 0}) exitWith {["letGo"] call _finish};

    private _now = diag_tickTime;
    private _dt = _now - (_state get "lastTime");
    _state set ["lastTime", _now];
    if (_dt > 1) then {_dt = 0};

    // shorten/lengthen top rope, bottom takes the rest
    private _up = inputAction "MoveForward" > 0;
    private _down = inputAction "MoveBack" > 0;
    private _speed = missionNamespace getVariable ["solar_60th_grapple_climbSpeed", 1.5];
    if (_up && {!_down}) then {
        if (ropeLength _ropeTop <= 1) exitWith {};
        ropeUnwind [_ropeTop, _speed, ((ropeLength _ropeTop) - 0.1) max 1];
        ropeUnwind [_ropeBottom, _speed, ((ropeLength _ropeBottom) + 0.1) min _total];
    };
    if (_down && {!_up}) then {
        ropeUnwind [_ropeTop, _speed * 2, ((ropeLength _ropeTop) + 0.1) min _total];
        ropeUnwind [_ropeBottom, _speed * 2, ((ropeLength _ropeBottom) - 0.1) max 0.5];
    };

    // W at the top = over the edge, S at the bottom = off
    if (_up && {ropeLength _ropeTop <= 1}) exitWith {["top"] call _finish};
    if (_down && {(getPos _unit select 2) < 1 || {ropeLength _ropeTop >= _total - 0.2}}) exitWith {["bottom"] call _finish};

    // gravity, wind, air drag, walking
    private _velocity = _state get "velocity";
    private _windForce = (wind vectorAdd (_velocity vectorMultiply -1)) vectorMultiply (9.8 / 53);
    private _acceleration = [0, 0, -9.8] vectorAdd _windForce vectorAdd (_state get "wallForce");
    _velocity = _velocity vectorAdd (_acceleration vectorMultiply _dt);
    private _newPos = (_state get "lastPos") vectorAdd (_velocity vectorMultiply _dt);

    // rope length limit (+1m), no swinging past the edge
    if ((_newPos distance _edge) > ((ropeLength _ropeTop) + 1)) then {
        _newPos = _edge vectorAdd ((vectorNormalized (_edge vectorFromTo _newPos)) vectorMultiply ((ropeLength _ropeTop) + 1));
        private _towardEdge = vectorNormalized (_newPos vectorFromTo _edge);
        _velocity = _velocity vectorAdd ((_towardEdge vectorMultiply (_velocity vectorDotProduct _towardEdge)) vectorMultiply -1);
    };

    // push out of anything within 0.85m (except ropes/trees/bushes)
    private _fnc_solid = {
        private _obj = _this select 2;
        private _name = str _obj;
        _name find "rope" < 0 && {!(_obj isKindOf "RopeSegment")} && {_name find " t_" < 0} && {_name find " b_" < 0}
    };
    private _radius = 0.85;
    for "_i" from 0 to 10 do {
        private _a = cos (36 * _i);
        private _b = sin (36 * _i);
        {
            private _end = _newPos vectorAdd ((vectorNormalized _x) vectorMultiply _radius);
            {
                if (_x call _fnc_solid) then {
                    _x params ["_hitPos", "_normal"];
                    if ((_newPos distance _hitPos) < 1) then {
                        _newPos = _hitPos vectorAdd ((vectorNormalized (_end vectorFromTo _newPos)) vectorMultiply _radius);
                    };
                    _velocity = _velocity vectorAdd ((_normal vectorMultiply (_velocity vectorDotProduct _normal)) vectorMultiply -1);
                };
            } forEach lineIntersectsSurfaces [_newPos, _end, _unit, objNull, true, 10, "FIRE", "NONE"];
        } forEach [[_a, _b, 0], [_a, 0, _b], [0, _a, _b]];
    };

    // sprint push off, A/D walk. only against a wall
    private _sprint = inputAction "Turbo" > 0;
    private _jump = false;
    private _jumpTime = 0;
    if (_sprint && {(_state get "sprintStart") == 0}) then {_state set ["sprintStart", _now]};
    if (!_sprint && {(_state get "sprintStart") > 0}) then {
        _jump = true;
        _jumpTime = _now - (_state get "sprintStart");
        _state set ["sprintStart", 0];
    };
    private _left = inputAction "TurnLeft" > 0;
    private _right = inputAction "TurnRight" > 0;
    private _wallForce = [0, 0, 0];
    if (_jump || _left || _right) then {
        private _ahead = _newPos vectorAdd ((vectorDir _unit) vectorMultiply (_radius + 0.3));
        private _against = (lineIntersectsSurfaces [_newPos, _ahead, _unit, objNull, true, 10, "GEOM", "NONE"]) findIf {_x call _fnc_solid} >= 0;
        if (!_against) exitWith {};
        if (_jump) then {
            private _force = ((((1.5 min _jumpTime) / 1.5) * 4.5) max 2.5);
            _velocity = _velocity vectorAdd ((vectorDir _unit) vectorMultiply -_force);
        };
        if (_right && {!_left}) then {_wallForce = vectorNormalized ((vectorDir _unit) vectorCrossProduct [0, 0, 1])};
        if (_left && {!_right}) then {_wallForce = vectorNormalized ((vectorDir _unit) vectorCrossProduct [0, 0, -1])};
    };
    _state set ["wallForce", _wallForce];

    _device setPosWorld (_newPos vectorAdd (_velocity vectorMultiply 0.1));
    _device setVectorDir (vectorDir _unit);
    _unit setPosWorld (_newPos vectorAdd [0, 0, -0.6]);
    _unit setVelocity [0, 0, 0];

    _state set ["velocity", _velocity];
    _state set ["lastPos", _newPos];
}, 0, _state] call CBA_fnc_addPerFrameHandler;
