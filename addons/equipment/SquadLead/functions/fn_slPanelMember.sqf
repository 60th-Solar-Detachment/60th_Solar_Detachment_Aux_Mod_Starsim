/*
 * Status lights for one member (0-3 green to black, -1 none).
 *   Ammo:     spare rifle mags. 6+ / 4-5 / 1-3 / 0
 *   Launcher: rockets incl. loaded. 3+ / 2 / 1 / 0, no light without a launcher
 *   Medical:  medScannerStatus
 *
 * Arguments:
 * 0: Squad member <OBJECT>
 *
 * Return Value:
 * [[ammo status, text], [launcher status, text], [medical status, text]] <ARRAY>
 */
params ["_member"];

private _medical = [_member] call solar_60th_fnc_medScannerStatus;
private _medicalCell = [_medical, ["OK", "INJURED", "CRITICAL", "KIA"] select _medical];
if (!alive _member) exitWith {[[-1, "-"], [-1, "-"], _medicalCell]};

// compatible mags cached per weapon
private _magazines = (magazines _member) apply {toLower _x};
private _fnc_spare = {
    params ["_weapon"];
    private _cache = missionNamespace getVariable ["solar_60th_slPanel_compatible", createHashMap];
    private _compatible = _cache get _weapon;
    if (isNil "_compatible") then {
        _compatible = (compatibleMagazines _weapon) apply {toLower _x};
        _cache set [_weapon, _compatible];
        solar_60th_slPanel_compatible = _cache;
    };
    {_x in _compatible} count _magazines
};

private _rifle = primaryWeapon _member;
private _ammoCell = if (_rifle == "") then {
    [3, "NO RIFLE"]
} else {
    private _spare = [_rifle] call _fnc_spare;
    [[3, 2, 2, 2, 1, 1] param [_spare, 0], format ["%1 MAGS", _spare]]
};

private _launcher = secondaryWeapon _member;
private _launcherCell = if (_launcher == "") then {
    [-1, "NONE"]
} else {
    private _loaded = parseNumber ((secondaryWeaponMagazine _member) isNotEqualTo []);
    private _spare = [_launcher] call _fnc_spare;
    [[3, 2, 1] param [_loaded + _spare, 0], format ["%1 + %2", _loaded, _spare]]
};

[_ammoCell, _launcherCell, _medicalCell]
