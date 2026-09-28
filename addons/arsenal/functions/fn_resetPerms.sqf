/* Removes vanilla and ACE engineer, medic, explosive, and pilot permissions. */

params [["_unit", objNull, [objNull]]];

if (isNull _unit || {!local _unit}) exitWith {false};

_unit setUnitTrait ["Medic", false];
_unit setVariable ["ace_medical_medicClass", 0, true];
_unit setUnitTrait ["engineer", false];
_unit setUnitTrait ["explosiveSpecialist", false];
_unit setVariable ["ACE_isEngineer", 0, true];
_unit setUnitTrait ["pilot", false, true];

hint "Permissions reset.";
diag_log format ["[60th Arsenal] Permissions reset for %1 (%2).", name _unit, getPlayerUID _unit];
true
