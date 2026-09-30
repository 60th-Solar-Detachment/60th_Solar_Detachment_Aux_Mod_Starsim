/*
 * Formats seconds as M:SS, or H:MM:SS past an hour.
 *
 * Arguments:
 * 0: Seconds <NUMBER>
 *
 * Return Value:
 * Formatted time <STRING>
 */
params ["_seconds"];

_seconds = floor (_seconds max 0);
private _hours = floor (_seconds / 3600);
private _minutes = floor ((_seconds mod 3600) / 60);
private _secs = [_seconds mod 60, 2] call CBA_fnc_formatNumber;

if (_hours > 0) exitWith {
    format ["%1:%2:%3", _hours, [_minutes, 2] call CBA_fnc_formatNumber, _secs]
};
format ["%1:%2", _minutes, _secs]
