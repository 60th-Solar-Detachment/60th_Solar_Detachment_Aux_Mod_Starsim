/* Grants vanilla and ACE engineer permissions to a local unit. */

params [["_unit", objNull, [objNull]]];

if (isNull _unit || {!local _unit}) exitWith {false};

_unit setUnitTrait ["engineer", true];
_unit setUnitTrait ["explosiveSpecialist", true];
_unit setVariable ["ACE_isEngineer", 2, true];

hint "Engineer and explosive specialist permissions granted.";
diag_log format ["[60th Arsenal] Engineer permissions granted to %1 (%2).", name _unit, getPlayerUID _unit];
true
