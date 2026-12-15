/*
 * Helmet on cTab's helmet cam list, or carrying a cTab helmet cam. cTab adds child classes itself so customs count.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Has a helmet cam <BOOL>
 */
params ["_unit"];

(headgear _unit) in (missionNamespace getVariable ["cTab_helmetClass_has_HCam", []])
|| {"ItemcTabHCam" in (items _unit)}
