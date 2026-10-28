/*
 * Loads one round from the unit's inventory into the wrist launcher, with a short progress bar. If another round is
 * already loaded, it's swapped out and given back.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 * 1: Round item <STRING> (default: "solar_60th_WristRocket_Ammo")
 */
params ["_unit", ["_item", "solar_60th_WristRocket_Ammo"]];

private _name = getText (configFile >> "CfgWeapons" >> _item >> "solar_60th_wristRocket_name");

[
    3,
    [_unit, _item, _name],
    {
        params ["_args"];
        _args params ["_unit", "_item", "_name"];

        // Re-check in case the ammo or vest was dropped while loading
        if !([_unit] call solar_60th_fnc_hasWristRocket) exitWith {};
        if !(_item in (items _unit)) exitWith {};

        _unit removeItem _item;
        if (_unit getVariable ["solar_60th_wristRocket_loaded", false]) then {
            [_unit, _unit getVariable ["solar_60th_wristRocket_round", "solar_60th_WristRocket_Ammo"], true] call CBA_fnc_addItem;
        };
        _unit setVariable ["solar_60th_wristRocket_round", _item];
        _unit setVariable ["solar_60th_wristRocket_loaded", true];
        [format ["%1 loaded", _name]] call ace_common_fnc_displayTextStructured;
    },
    {},
    format ["Loading %1...", toLower _name]
] call ace_common_fnc_progressBar;
