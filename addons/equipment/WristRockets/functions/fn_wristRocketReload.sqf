/*
 * The reload key. Empty: loads the same kind of round as last time if one is carried, otherwise the first kind
 * carried. Loaded: swaps to the next kind carried, so pressing it again cycles rocket > grapple hook > rocket.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 */
params ["_unit"];

private _rounds = call solar_60th_fnc_wristRocketRounds;
private _items = items _unit;
private _carried = _rounds select {_x in _items};
private _current = _unit getVariable ["solar_60th_wristRocket_round", "solar_60th_WristRocket_Ammo"];

if !(_unit getVariable ["solar_60th_wristRocket_loaded", false]) exitWith {
    if (_carried isEqualTo []) exitWith {["No wrist launcher ammo"] call ace_common_fnc_displayTextStructured};
    [_unit, [_carried select 0, _current] select (_current in _carried)] call solar_60th_fnc_wristRocketLoad;
};

// Next kind after the loaded one, wrapping round
private _others = _carried - [_current];
if (_others isEqualTo []) exitWith {
    [format ["%1 already loaded", getText (configFile >> "CfgWeapons" >> _current >> "solar_60th_wristRocket_name")]] call ace_common_fnc_displayTextStructured;
};
private _index = _rounds find _current;
private _next = _others select 0;
{
    if ((_rounds find _x) > _index) exitWith {_next = _x};
} forEach _others;

[_unit, _next] call solar_60th_fnc_wristRocketLoad;
