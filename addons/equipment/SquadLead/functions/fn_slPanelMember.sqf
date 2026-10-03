/*
 * A squad member's status lights on the Squad Lead Panel (0 = green, 1 = yellow, 2 = red, 3 = black, -1 = no light).
 *
 *   Ammo:     spare magazines for their rifle, not counting the loaded one. 6+ green, 4-5 yellow, 1-3 red, none black
 *   Launcher: rockets for their launcher, loaded plus carried. 3+ green (loaded and 2 or more spare), 2 yellow
 *             (loaded and 1 spare), 1 red (just the loaded one), 0 black. No launcher: no light
 *   Medical:  the Med Scanner's status (solar_60th_fnc_medScannerStatus). OK green, injured yellow, critical red, KIA black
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

// Magazines they carry that a weapon can load. Compatible magazines are worked out once per weapon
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
