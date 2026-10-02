/* Grants vanilla medic and ACE medic-level permissions to a local unit. */

params [["_unit", objNull, [objNull]]];

if (isNull _unit || {!local _unit}) exitWith {false};

_unit setUnitTrait ["Medic", true];
_unit setVariable ["ace_medical_medicClass", 1, true];

hint "Medic Basic permissions granted.";
diag_log format ["[60th Arsenal] Medic Basic permissions granted to %1 (%2).", name _unit, getPlayerUID _unit];
true
