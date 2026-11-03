#include "script_component.hpp"
/*
 *  Handles relevant code to be run post init.
 *
 *  Arguments:
 *	None
 *
 *  Return Value:
 *  None
 *
 *  Example:
 *  call solar_60th_twoPrimary_XEH_PostInit
 *
 *  Public: No
 */


call FUNC(addEventHandlers);

[[0], QGVAR(arsenalActions), "Two Primary Weapons", [
	["text", "Text", {true}, "Swap Primary Weapons"],
	["statement", "Statement", {true}, ""],
	["button", "Switch", {true}, "", {}, {[0, ace_arsenal_center] call FUNC(switchPrimaryHandler); [true] call ace_arsenal_fnc_refresh}]
]] call ace_arsenal_fnc_addAction;

GVAR(addACEweight) = isClass (configFile >> "CfgPatches" >> "ace_movement");
