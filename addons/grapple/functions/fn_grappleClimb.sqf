/*
 * Puts the unit on a grapple rope, from below or from the top, and runs the climb on the unit's machine.
 * The movement is Advanced Urban Rappelling's (Seth Duda, MIT, see LICENSE_AUR.txt): the unit hangs off the rope
 * against the wall under gravity and wind, held by the rope's length, pushed out of walls, and can aim and shoot.
 *
 * W climbs (shortens the rope), S rappels down, A/D walk along the wall, hold and release Sprint to push off the
 * wall (longer hold, bigger push), V (step over) or the Let Go action drops off. Climbing to the top puts the unit
 * on the ledge, rappelling to the bottom puts them on the ground.
 *
 * Without a grapple anchor (Rappel Down from a ledge, fn_grappleFindRappel), the ledge is passed in and the rope is
 * only there while the unit is on it.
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

// Something non-null while on a rope, the grapple anchor when there is one (the server checks who's on its rope)
_unit setVariable ["solar_60th_grapple_climbing", [_unit, _anchor] select _hasAnchor, true];
_unit setVariable ["solar_60th_grapple_letGo", false];

// Full rope, the edge down to the ground plus a little to spare
private _total = (_edge select 2) - _groundZ + 1;

// The rope point (posWorld of the hidden rappel device, about chest height). From the top: 1.5 m out and level with
// the edge, swinging in to the wall. From below: off the ground, just off the wall
private _start = if (_fromTop) then {
    _edge vectorAdd (_out vectorMultiply 1.5)
} else {
    private _p = _edge vectorAdd (_out vectorMultiply 0.8);
    [_p select 0, _p select 1, _groundZ + 1.6]
};

// Hidden anchor at the edge and the hidden rappel device the ropes hang off. Ropes need a vehicle to hang from, so
// the device is a static weapon, like AUR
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

// Top rope: device up to the edge. Bottom rope: the rest, hanging below the climber
private _topLength = (((_start distance _edge) - 1) max 1) min _total;
private _ropeTop = ropeCreate [_device, [0, 0.15, 0], _rappelAnchor, [0, 0, 0], _topLength];
private _ropeBottom = ropeCreate [_device, [-0.15, 0, 0], (_total - _topLength) max 0.5];
_ropeTop allowDamage false;
_ropeBottom allowDamage false;

// So the server can take it all down if this machine disconnects mid-climb (fn_grappleInit)
_unit setVariable ["solar_60th_grapple_rig", [_device, _rappelAnchor, _anchor], true];

// The grapple's own hanging rope comes down while someone is on it (this rope replaces it)
if (_hasAnchor) then {[_anchor] remoteExecCall ["solar_60th_fnc_grappleSetHanging", 2]};

_unit setPosWorld (_start vectorAdd [0, 0, -0.6]);
_unit setVectorDir (_out vectorMultiply -1);

// Rope animation for the weapon in hand, and back to it whenever something else takes over (switching weapons,
// the engine trying to play falling). Other machines play the _No_Actions copy (fn_grappleRopeRemote)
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
        // Rope animations swap between themselves (aim, lower, pistol). Keep other machines in step
        if (_anim in ["solar_60th_rope_aim", "solar_60th_rope_idle", "solar_60th_rope_aim_pistol", "solar_60th_rope_idle_pistol"]) then {
            _unit setVariable ["solar_60th_grapple_anim", _anim + "_no_actions", true];
        };
    };
}];
_unit setVariable ["solar_60th_grapple_fncAnim", _fnc_anim];

// Sounds and the animation everyone else sees, including anyone joining while the unit is on the rope (the JIP entry
// is cleared when the climb ends)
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

        // Onto the ledge, or down onto the ground when it's within 5 m (like AUR, letting go low is a step down,
        // not a fall). No damage from being put there for a moment, unless something else already stops it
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

    // Climb and rappel: shorten or let out the top rope, the bottom rope takes up the difference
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

    // At the top with W held: over the edge. At the bottom with S held: off onto the ground
    if (_up && {ropeLength _ropeTop <= 1}) exitWith {["top"] call _finish};
    if (_down && {(getPos _unit select 2) < 1 || {ropeLength _ropeTop >= _total - 0.2}}) exitWith {["bottom"] call _finish};

    // Gravity, wind (and the air pushing back as the climber swings), walking on the wall
    private _velocity = _state get "velocity";
    private _windForce = (wind vectorAdd (_velocity vectorMultiply -1)) vectorMultiply (9.8 / 53);
    private _acceleration = [0, 0, -9.8] vectorAdd _windForce vectorAdd (_state get "wallForce");
    _velocity = _velocity vectorAdd (_acceleration vectorMultiply _dt);
    private _newPos = (_state get "lastPos") vectorAdd (_velocity vectorMultiply _dt);

    // Held by the rope: no further than its length (plus 1 m) from the edge, and no swinging past it
    if ((_newPos distance _edge) > ((ropeLength _ropeTop) + 1)) then {
        _newPos = _edge vectorAdd ((vectorNormalized (_edge vectorFromTo _newPos)) vectorMultiply ((ropeLength _ropeTop) + 1));
        private _towardEdge = vectorNormalized (_newPos vectorFromTo _edge);
        _velocity = _velocity vectorAdd ((_towardEdge vectorMultiply (_velocity vectorDotProduct _towardEdge)) vectorMultiply -1);
    };

    // Pushed out of anything within 0.85 m (not ropes, trees or bushes), sliding along it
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

    // Sprint: hold and release to push off the wall, A/D to walk along it. Only while against a wall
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
