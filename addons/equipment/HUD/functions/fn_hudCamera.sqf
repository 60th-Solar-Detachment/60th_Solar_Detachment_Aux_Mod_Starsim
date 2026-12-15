/*
 * Helmet cam render camera, one camera to solar60hudcam for both the HUD feed and the menu preview.
 * Mounted like cTab does it: head on foot, behind the vehicle when mounted (only if 3rd person is on).
 *
 * Arguments:
 * 0: Unit to watch, objNull for none <OBJECT>
 * 1: View mode: 0 = normal, 1 = night vision, 2 = thermal (white hot) <NUMBER>
 *
 * Return Value:
 * Problem to show instead of the feed, "" when the feed is live <STRING>
 */
params ["_host", "_mode"];

private _renderTarget = "solar60hudcam";
private _fnc_destroy = {
    private _current = missionNamespace getVariable ["solar_60th_hud_cam", []];
    if (_current isNotEqualTo []) then {
        _current params ["_cam", "_target"];
        _cam cameraEffect ["TERMINATE", "BACK", _renderTarget];
        camDestroy _cam;
        deleteVehicle _target;
    };
    solar_60th_hud_cam = [];
};

private _inVehicle = !isNull objectParent _host;
private _problem = switch (true) do {
    case (isNull _host): {"NO FEED"};
    case (!alive _host): {"SIGNAL LOST"};
    case !([_host] call solar_60th_fnc_hudHasCam): {"NO HELMET CAM"};
    case (_inVehicle && {difficultyOption "thirdPersonView" == 0}): {"NO SIGNAL IN VEHICLE"};
    case (!isPiPEnabled): {"TURN ON PIP IN VIDEO OPTIONS"};
    default {""};
};
if (_problem != "") exitWith {
    call _fnc_destroy;
    _problem
};

// rebuild if they get in/out of a vehicle or it comes loose
private _current = missionNamespace getVariable ["solar_60th_hud_cam", []];
if (_current isNotEqualTo []) then {
    _current params ["_cam", "", "_oldHost", "_oldInVehicle"];
    if (isNull _cam || {_oldHost != _host} || {_oldInVehicle != _inVehicle} || {isNull attachedTo _cam}) then {
        call _fnc_destroy;
        _current = [];
    };
};

if (_current isEqualTo []) then {
    private _mount = [_host, objectParent _host] select _inVehicle;
    private _target = "Sign_Sphere10cm_F" createVehicleLocal [0, 0, 0];
    hideObject _target;
    _target attachTo [_mount, [[0, 8, 1], [0, 8, 2]] select _inVehicle];

    private _cam = "camera" camCreate (getPosATL _mount);
    _cam camPrepareFov 0.7;
    _cam camPrepareTarget _target;
    _cam camCommitPrepared 0;
    if (_inVehicle) then {
        _cam attachTo [_mount, [0, -8, 4]];
    } else {
        _cam attachTo [_host, [0.12, 0, 0.15], "Head"];
    };
    _cam cameraEffect ["INTERNAL", "BACK", _renderTarget];
    solar_60th_hud_cam = [_cam, _target, _host, _inVehicle];
    solar_60th_hud_camMode = -1; // apply the view mode below
    solar_60th_hud_camRehook = diag_tickTime + 1;
};

// cTab, arsenal, zeus, the map etc can unhook the render target and leave it black. re-hook every second
if (diag_tickTime >= (missionNamespace getVariable ["solar_60th_hud_camRehook", 0])) then {
    solar_60th_hud_camRehook = diag_tickTime + 1;
    (solar_60th_hud_cam select 0) cameraEffect ["INTERNAL", "BACK", _renderTarget];
    solar_60th_hud_camMode = -1;
};

if (_mode != (missionNamespace getVariable ["solar_60th_hud_camMode", -1])) then {
    _renderTarget setPiPEffect [[0, 1, 2] select _mode];
    solar_60th_hud_camMode = _mode;
};

""
