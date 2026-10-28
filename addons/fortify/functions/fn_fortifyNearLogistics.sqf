/*
 * Returns whether the unit is within range of a live logistics vehicle.
 *
 * Arguments:
 * 0: Unit <OBJECT>
 *
 * Return Value:
 * Near a logistics vehicle <BOOL>
 */
params ["_unit"];

(nearestObjects [_unit, solar_60th_fortify_logisticsVehicles, solar_60th_fortify_logisticsRadius]) findIf {alive _x} != -1
