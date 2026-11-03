#include "..\script_component.hpp"
/*
 *  Handles switching primary: holsters the weapon in hand, stores it, and after the delay takes out the other one.
 *
 *  Arguments:
 *  0: Delay <NUMBER>
 *  1: Unit <OBJECT> (default: the unit you control, so Zeus remote control swaps that unit's weapons)
 *
 *  Return Value:
 *  None
 *
 *  Example:
 *  [1.4] call solar_60th_twoPrimary_fnc_switchPrimaryHandler
 *
 *  Public: Yes
 */


params ["_delay", ["_unit", call CBA_fnc_currentUnit]];

private _weapon = primaryWeapon _unit;
if (!GVAR(Enabled) || {_weapon isNotEqualTo "" && {!([_weapon] call FUNC(weaponAllowed))}}) exitWith {};

// Already mid-swap: a second press during the holster delay would run the swap twice and lose a weapon
if (_unit getVariable [QGVAR(switching), false]) exitWith {};
_unit setVariable [QGVAR(switching), true];

// Store the weapon in hand under its slot, then take out the one stored under the other
private _secondPrimaryEquipped = _unit getVariable [QGVAR(secondPrimaryEquipped),false];
private _storeVar = [QGVAR(primaryPrimaryInfo), QGVAR(secondPrimaryInfo)] select _secondPrimaryEquipped;
_unit action ["SwitchWeapon", _unit, _unit, 299]; //Put weapon away action.
_unit setVariable [_storeVar, (getUnitLoadout _unit) select 0, true];

[
	{
		params ["_unit", "_weapon", "_secondPrimaryEquipped"];
		_unit setVariable [QGVAR(switching), false];

		// Died, or switched unit, during the holster: leave everything as it is
		if (!alive _unit || {_unit isNotEqualTo (call CBA_fnc_currentUnit)} || {primaryWeapon _unit isNotEqualTo _weapon}) exitWith {};

		private _takeVar = [QGVAR(secondPrimaryInfo), QGVAR(primaryPrimaryInfo)] select _secondPrimaryEquipped;
		private _weaponInfo =+ (_unit getVariable [_takeVar, []]);
		_unit removeWeaponGlobal _weapon;
		if (_weaponInfo isNotEqualTo []) then {
			[_unit, _weaponInfo deleteAt 0] call CBA_fnc_addWeaponWithoutItems;
			{
				if (_x isEqualTo []) then {continue};
				if (_x isEqualType []) then {
					_unit addWeaponItem [primaryWeapon _unit, [_x#0, _x#1], true];
				} else {
					_unit addPrimaryWeaponItem _x;
				};
			} forEach _weaponInfo;
		};
		_unit setVariable [QGVAR(secondPrimaryEquipped), !_secondPrimaryEquipped];
		if (primaryWeapon _unit isNotEqualTo "") then {
			private _muzzleIndex = (_unit weaponsInfo [primaryWeapon _unit, false])#0#0;
			_unit action ["SwitchWeapon", _unit, _unit, _muzzleIndex];
		};
		[_unit] call FUNC(updateShownWeapon);
	},
	[_unit, _weapon, _secondPrimaryEquipped],
	_delay
] call CBA_fnc_waitAndExecute;
