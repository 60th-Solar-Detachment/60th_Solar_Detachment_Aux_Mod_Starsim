#include "..\script_component.hpp"
/*
 *  Format of
 *  private _weapon = primaryWeapon player;
 *  private _weaponInfo = ((weaponsItems player) select {_x#0 isEqualTo _weapon})#0;
 * 
 *  Arguments:
 *  0: Weapon info, as weaponsItems gives it <ARRAY>
 *  1: Unit <OBJECT> (default: the unit you control)
 * 
 *  Return Value:
 *  None
 * 
 *  Example:
 *  [_weaponInfo] call solar_60th_twoPrimary_fnc_addSecondWeapon
 * 
 *  Public: Yes
 */

params ["_weaponInfo", ["_unit", call CBA_fnc_currentUnit]];

private _secondPrimaryEquipped = _unit getVariable [QGVAR(secondPrimaryEquipped),false];

if (_secondPrimaryEquipped) then {
    _unit setVariable [QGVAR(primaryPrimaryInfo),_weaponInfo,true];
} else {
    _unit setVariable [QGVAR(secondPrimaryInfo),_weaponInfo,true];
};

[_unit] call FUNC(updateShownWeapon);
