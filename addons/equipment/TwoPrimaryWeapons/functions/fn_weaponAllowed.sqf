#include "..\script_component.hpp"
/*
 *  Whether a weapon can be carried as one of the two primaries: not on the blacklist setting, and on the whitelist
 *  setting when that has anything in it.
 *
 *  Arguments:
 *  0: Weapon class <STRING>
 *
 *  Return Value:
 *  Allowed <BOOL>
 *
 *  Example:
 *  [primaryWeapon _unit] call solar_60th_twoPrimary_fnc_weaponAllowed
 *
 *  Public: No
 */

params [["_weapon", ""]];

private _weaponLowered = toLowerANSI _weapon;
private _whitelist = parseSimpleArray GVAR(whitelistedClasses) apply {toLowerANSI _x};
private _blacklist = parseSimpleArray GVAR(blacklistedClasses) apply {toLowerANSI _x};

!(_weaponLowered in _blacklist) && {_whitelist isEqualTo [] || {_weaponLowered in _whitelist}}
