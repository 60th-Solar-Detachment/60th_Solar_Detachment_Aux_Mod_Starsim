#include "..\script_component.hpp"
/*
 *  Updates shown weapon based on the unit's currently equipped primary.
 *
 *  Arguments:
 *  0: Unit <OBJECT> (default: the unit you control)
 *
 *  Return Value:
 *  None
 *
 *  Example:
 *  [_unit] call solar_60th_twoPrimary_fnc_updateShownWeapon
 *
 *  Public: No
 */

params [["_unit", call CBA_fnc_currentUnit, [objNull]]];
if (isNull _unit) exitWith {};

if (!isNull objectParent _unit) exitWith {}; //Unit is in vehicle.

private _currentWeaponObjects = _unit getVariable [QGVAR(currentWeaponObjects),[]];
private _secondPrimaryEquipped = _unit getVariable [QGVAR(secondPrimaryEquipped),false];
private _weaponInfo = if (_secondPrimaryEquipped) then {
	_unit getVariable [QGVAR(primaryPrimaryInfo),[]];
} else {
	_unit getVariable [QGVAR(secondPrimaryInfo),[]];
};
private _currentPositionSelection = [GVAR(selectedPositionSecondary), GVAR(selectedPositionPrimary)] select _secondPrimaryEquipped;

private _objects = [];

{
	if (GVAR(addACEweight)) then {
		private _weaponMass = _x getVariable [QGVAR(mass), 0];
		[_unit, _unit, -_weaponMass] call ace_movement_fnc_addLoadToUnitContainer;
	};
	deleteVehicle _x;
} forEach _currentWeaponObjects;

if ((_currentPositionSelection isEqualTo [[[]]]) || (count _weaponInfo isNotEqualTo 7)) exitWith {};

{
	private _holder = createVehicle [QGVAR(GWH),[0,0,0]];
	_holder addWeaponWithAttachmentsCargoGlobal [_weaponInfo, 1];
	if (GVAR(addACEweight)) then {
		private _weaponMass = loadAbs _holder;
		_holder setVariable [QGVAR(mass), _weaponMass];
		[_unit, _unit, _weaponMass] call ace_movement_fnc_addLoadToUnitContainer;
	};
	_holder setDamage 1;
	_holder attachTo [_unit, _x#2, _x#0, true];
	_holder setVectorDirAndUp _x#1;
	_objects pushBack _holder;
} forEach _currentPositionSelection;
_unit setVariable [QGVAR(currentWeaponObjects), _objects, true];

/*
	Positions array:
	[mempoint,vectordirandup,position]
*/
