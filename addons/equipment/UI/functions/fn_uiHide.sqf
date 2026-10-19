/*
 * Hides a control, or every control in an array (nested arrays too) or in a hashmap's values.
 *
 * Arguments:
 * Control, array or hashmap of controls <CONTROL|ARRAY|HASHMAP>
 *
 * Return Value:
 * None
 */
if (_this isEqualType controlNull) exitWith {_this ctrlShow false};
if (_this isEqualType createHashMap) exitWith {{_y call solar_60th_fnc_uiHide} forEach _this};
{_x call solar_60th_fnc_uiHide} forEach _this;
