#include "..\script_component.hpp"
/*
 *  Adds keybindings required for the mod to function.
 * 
 *  Arguments:
 *  None
 * 
 *  Return Value:
 *  None
 * 
 *  Example:
 *  call solar_60th_twoPrimary_fnc_addCBAKeybinds
 * 
 *  Public: No
 */



[
	"60th Solar Detachment",
	QGVAR(SwitchToSecondPrimary),
	[
		"Switch to Second Primary",
		"Switch to second primary weapon"
	],
	{
		if (commandingMenu isNotEqualTo "") exitWith {};
		if (!(GVAR(launchers)) && ((secondaryWeapon player) isNotEqualTo "")) exitWith {};
		private _delay = [0.7, 0.1] select (currentWeapon player isEqualTo ""); // time for the holster animation before the swap
		[_delay] call FUNC(switchPrimaryHandler)
	},
	{
    	//Keyup
	},
	[
		0x05, // 4
		[
			false,
			false,
			false
		]
	]
] call CBA_fnc_addKeybind;
