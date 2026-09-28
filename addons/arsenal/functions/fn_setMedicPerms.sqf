/* Grants vanilla medic and ACE doctor-level permissions to a local unit. */

params [["_unit", objNull, [objNull]]];

if (isNull _unit || {!local _unit}) exitWith {false};

_unit setUnitTrait ["Medic", true];
_unit setVariable ["ace_medical_medicClass", 2, true];

hint "Medic permissions granted.";
diag_log format ["[60th Arsenal] Medic permissions granted to %1 (%2).", name _unit, getPlayerUID _unit];
true
