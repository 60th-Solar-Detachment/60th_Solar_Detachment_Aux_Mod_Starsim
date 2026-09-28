/* Grants the custom 60th pilot trait to a local unit. */

params [["_unit", objNull, [objNull]]];

if (isNull _unit || {!local _unit}) exitWith {false};

_unit setUnitTrait ["pilot", true, true];

hint "Pilot permissions granted.";
diag_log format ["[60th Arsenal] Pilot permissions granted to %1 (%2).", name _unit, getPlayerUID _unit];
true
