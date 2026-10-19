#include "..\script_component.hpp"
/*
 *  Handles switching primary.
 * 
 *  Arguments:
 *  0: Delay <NUMBER>
 * 
 *  Return Value:
 *  None
 * 
 *  Example:
 *  [1.4] call solar_60th_twoPrimary_fnc_switchPrimaryHandler
 * 
 *  Public: Yes
 */


params ["_delay"];

private _weapon = primaryWeapon player;
private _systemEnabled = GVAR(Enabled);
private _weaponIsValid = true;
if (_systemEnabled && (_weapon isNotEqualTo "")) then {
	private _weaponLowered = toLowerANSI _weapon;
	private _whitelist = (parseSimpleArray GVAR(whitelistedClasses) apply {toLowerANSI _x});
	private _blacklist = (parseSimpleArray GVAR(blacklistedClasses) apply {toLowerANSI _x});
	private _whitelistHasValues = _whitelist isNotEqualTo [];

	private _matchesWhitelist = (!_whitelistHasValues) || (_weaponLowered in _whitelist);
	private _matchesBlacklist = _weaponLowered in _blacklist;

	_weaponIsValid = (!_matchesBlacklist) && _matchesWhitelist;
};

if ((!_systemEnabled) || (!_weaponIsValid)) exitWith {};

// Already mid-swap: a second press during the holster delay would run the swap twice and lose a weapon
if (player getVariable [QGVAR(switching), false]) exitWith {};
player setVariable [QGVAR(switching), true];

private _secondPrimaryEquipped = player getVariable [QGVAR(secondPrimaryEquipped),false];
if (_secondPrimaryEquipped) then {
	//De-equip second primary.
	private _secondPrimaryInfo = (getUnitLoadout player) select 0;
	player action ["SwitchWeapon", player, player, 299]; //Put weapon away action.
	player setVariable [QGVAR(secondPrimaryInfo), _secondPrimaryInfo,true];
	[
		{
			params ["_weapon"];
			private _primaryPrimaryInfo =+ (player getVariable [QGVAR(primaryPrimaryInfo),[]]);
			player removeWeaponGlobal _weapon;
			//player addWeaponGlobal _primaryPrimaryInfo#0;
			[player, _primaryPrimaryInfo#0] call CBA_fnc_addWeaponWithoutItems;
			_primaryPrimaryInfo deleteAt 0;
			{
				if (_x isEqualTo []) then {continue};
				if (typeName _x isEqualTo "ARRAY") then {
					player addWeaponItem [primaryWeapon player,[_x#0,_x#1],true];
					//player addPrimaryWeaponItem _x#0;
					//player setAmmo [primaryWeapon player, _x#1];
				} else {
					player addPrimaryWeaponItem _x;
				};
			} forEach _primaryPrimaryInfo;
			player setVariable [QGVAR(secondPrimaryEquipped), false];
			player setVariable [QGVAR(switching), false];
			if (primaryWeapon player isNotEqualTo "") then {
				private _muzzleIndex = (player weaponsInfo [primaryWeapon player, false])#0#0;
				player action ["SwitchWeapon", player, player, _muzzleIndex];
			};
			call FUNC(updateShownWeapon);
		},
		[
			_weapon
		],
		_delay
	] call CBA_fnc_waitAndExecute;
} else {
	//Equip second primary.
	private _weapon = primaryWeapon player;
	private _primaryPrimaryInfo = (getUnitLoadout player) select 0;
	private _shouldBeshown = getNumber (configFile >> "CfgWeapons" >> _weapon >> "WeaponSlotsInfo" >> "holsterScale") isNotEqualTo 0;
	player action ["SwitchWeapon", player, player, 299]; //Put weapon away action.
	player setVariable [QGVAR(primaryPrimaryInfo), _primaryPrimaryInfo,true];
	[
		{
			params["_weapon"];
			private _secondPrimaryInfo =+ (player getVariable [QGVAR(secondPrimaryInfo),[]]);
			player removeWeaponGlobal _weapon;
			//player addWeaponGlobal _secondPrimaryInfo#0;
			[player, _secondPrimaryInfo#0] call CBA_fnc_addWeaponWithoutItems;
			_secondPrimaryInfo deleteAt 0;
			{
				if (_x isEqualTo []) then {continue};
				if (typeName _x isEqualTo "ARRAY") then {
					player addWeaponItem [primaryWeapon player,[_x#0,_x#1],true];
					//player addPrimaryWeaponItem _x#0;
					//player setAmmo [primaryWeapon player, _x#1];
				} else {
					player addPrimaryWeaponItem _x;
				};
			} forEach _secondPrimaryInfo;
			player setVariable [QGVAR(secondPrimaryEquipped), true];
			player setVariable [QGVAR(switching), false];
			if (primaryWeapon player isNotEqualTo "") then {
				private _muzzleIndex = (player weaponsInfo [primaryWeapon player, false])#0#0;
				player action ["SwitchWeapon", player, player, _muzzleIndex];
			};
			call FUNC(updateShownWeapon);
		},
		[
			_weapon
		],
		_delay
	] call CBA_fnc_waitAndExecute;
};
