/*
 * Whether a unit has a cTab helmet cam: their helmet is on cTab's helmet cam list, or they carry a cTab helmet camera.
 * cTab expands its list to every child class at start, so every 60th helmet and every custom built on one counts.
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
