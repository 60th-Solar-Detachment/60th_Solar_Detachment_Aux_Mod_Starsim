#include "..\script_component.hpp"
/*
 *  Adds event handlers required for the mod to function.
 * 
 *  Arguments:
 *  None
 * 
 *  Return Value:
 *  None
 * 
 *  Example:
 *  call solar_60th_twoPrimary_fnc_addEventHandlers
 * 
 *  Public: No
 */


// The unit you control (CBA player events follow Zeus remote control)
[
	"loadout",
	{
		params ["_unit"];
		private _secondPrimaryEquipped = _unit getVariable [QGVAR(secondPrimaryEquipped),false];
		private _weapon = primaryWeapon _unit;
		//Keep the stored info of whichever primary is in hand up to date.
		private _weaponInfo = ((weaponsItems _unit) select {_x#0 isEqualTo _weapon})#0;
		_unit setVariable [[QGVAR(primaryPrimaryInfo), QGVAR(secondPrimaryInfo)] select _secondPrimaryEquipped, _weaponInfo, true];
	}
] call CBA_fnc_addPlayerEventHandler;

// Class handlers, so they follow respawns and remote-controlled units. Only units that carry a stowed weapon do anything
["CAManBase", "Killed", {
	params ["_unit"];
	if (!local _unit) exitWith {};
	if (isNil {_unit getVariable QGVAR(primaryPrimaryInfo)} && {isNil {_unit getVariable QGVAR(secondPrimaryInfo)}}) exitWith {};
	private _objects = _unit getVariable [QGVAR(currentWeaponObjects),[]];
	private _secondPrimaryEquipped = _unit getVariable [QGVAR(secondPrimaryEquipped),false];
	private _weaponInfo = _unit getVariable [[QGVAR(secondPrimaryInfo), QGVAR(primaryPrimaryInfo)] select _secondPrimaryEquipped, []];
	_unit setVariable [QGVAR(secondPrimaryInfo),[],true];
	_unit setVariable [QGVAR(primaryPrimaryInfo),[],true];
	_unit setVariable [QGVAR(secondPrimaryEquipped),false];
	if (_objects isEqualTo []) exitWith {}; // No other guns.
	{
		if (GVAR(addACEweight)) then {
			private _weaponMass = _x getVariable [QGVAR(mass), 0];
			[_unit, _unit, -_weaponMass] call ace_movement_fnc_addLoadToUnitContainer;
		};
		deleteVehicle _x;
	} forEach _objects;
	_unit setVariable [QGVAR(currentWeaponObjects),[]];
	if (_weaponInfo isEqualTo []) exitWith {};
	private _holder = createVehicle ["WeaponHolderSimulated",[0,0,0]];
	_holder addWeaponWithAttachmentsCargoGlobal [_weaponInfo, 1];
	_holder setPosASL (getPosASL _unit);
}] call CBA_fnc_addClassEventHandler;

["CBA_loadoutSet", {
	if (is3DEN) exitWith {};
	params ["_unit", "_loadout", "_extradata"];
	private _secondPrimaryInfo = _extradata getOrDefault [QGVAR(secondPrimaryInfo),[]];
	private _primaryPrimaryInfo = _extradata getOrDefault [QGVAR(primaryPrimaryInfo),[]];
	private _secondPrimaryEquipped = _extradata getOrDefault [QGVAR(secondPrimaryEquipped),false];
	_unit setVariable [QGVAR(secondPrimaryInfo), _secondPrimaryInfo,true];
	_unit setVariable [QGVAR(primaryPrimaryInfo), _primaryPrimaryInfo,true];
	_unit setVariable [QGVAR(secondPrimaryEquipped), _secondPrimaryEquipped,true];
	[_unit] call FUNC(validateWeapons);
	[_unit] call FUNC(updateShownWeapon);
}] call CBA_fnc_addEventHandler;

["CBA_loadoutGet", {
	if (is3DEN) exitWith {};
	params ["_unit", "_loadout", "_extradata"];
	private _primaryPrimaryInfo =+ (_unit getVariable [QGVAR(primaryPrimaryInfo), []]);
	private _secondPrimaryInfo =+ (_unit getVariable [QGVAR(secondPrimaryInfo), []]);
	private _secondPrimaryEquipped = (_unit getVariable [QGVAR(secondPrimaryEquipped),false]);
	_extradata set [QGVAR(primaryPrimaryInfo), _primaryPrimaryInfo];
	_extradata set [QGVAR(secondPrimaryInfo), _secondPrimaryInfo];
	_extradata set [QGVAR(secondPrimaryEquipped), _secondPrimaryEquipped];
}] call CBA_fnc_addEventHandler;

["CAManBase", "GetInMan", {
	params ["_unit"];
	if (!local _unit) exitWith {};
	{
		if (GVAR(addACEweight)) then {
			private _weaponMass = _x getVariable [QGVAR(mass), 0];
			[_unit, _unit, -_weaponMass] call ace_movement_fnc_addLoadToUnitContainer;
		};
		deleteVehicle _x;
	} forEach (_unit getVariable [QGVAR(currentWeaponObjects),[]]);
}] call CBA_fnc_addClassEventHandler;

["CAManBase", "GetOutMan", {
	params ["_unit"];
	if (!local _unit || {isNil {_unit getVariable QGVAR(primaryPrimaryInfo)} && {isNil {_unit getVariable QGVAR(secondPrimaryInfo)}}}) exitWith {};
	[_unit] call FUNC(updateShownWeapon);
}] call CBA_fnc_addClassEventHandler;

if (isServer) then {
	addMissionEventHandler ["HandleDisconnect", {
		params ["_unit", "_id", "_uid", "_name"];
		private _weaps = _unit getVariable [QGVAR(currentWeaponObjects), []];
		{
			deleteVehicle _x;
		} forEach _weaps;
	}];
};

["ace_arsenal_loadoutVerified", {
    params ["", "_extendedInfo"];
    private _varToCheck = [QGVAR(secondPrimaryInfo), QGVAR(primaryPrimaryInfo)] select (_extendedInfo getOrDefault [QGVAR(secondPrimaryEquipped), false]);
    private _weaponData = _extendedInfo getOrDefault [_varToCheck, []];
    if (_weaponData isNotEqualTo []) then {
        if !((_weaponData select 0) call ace_arsenal_fnc_baseWeapon in ace_arsenal_virtualItemsFlat) then {
            _extendedInfo deleteAt _varToCheck;
        } else {
            {
                private _class = _x param [0, ""];
                private _defaultValue = ["", []] select (_x isEqualType []);
                if (_class != "" && {!(_class in ace_arsenal_virtualItemsFlat)}) then {
                    _weaponData set [_forEachIndex + 1, _defaultValue];
                };
            } forEach (_weaponData select [1]);
        };
    };
}] call CBA_fnc_addEventHandler;
