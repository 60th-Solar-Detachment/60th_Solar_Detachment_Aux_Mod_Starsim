#include "..\script_component.hpp"
/*
 *  Author: Jenna
 *
 *  Clears a unit's stored primaries that the whitelist / blacklist settings don't allow. Run when a loadout is set.
 *
 *  Arguments:
 *  0: Unit <OBJECT>
 *
 *  Return Value:
 *  None
 *
 *  Example:
 *  [_unit] call solar_60th_twoPrimary_fnc_validateWeapons
 *
 *  Public: No
 */

params ["_unit"];

// Drop a stored weapon the whitelist / blacklist settings don't allow. Shared like the rest of the stored info
{
	private _weapon = (_unit getVariable [_x, []]) param [0, ""];
	if (_weapon isNotEqualTo "" && {!([_weapon] call FUNC(weaponAllowed))}) then {
		_unit setVariable [_x, nil, true];
	};
} forEach [QGVAR(primaryPrimaryInfo), QGVAR(secondPrimaryInfo)];
