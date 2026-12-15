/*
 * All loadable rounds (solar_60th_wristRocket_round = 1), rocket first. Cached.
 *
 * Return Value:
 * Item classes <ARRAY>
 */
private _rounds = missionNamespace getVariable "solar_60th_wristRocket_rounds";
if (!isNil "_rounds") exitWith {_rounds};

_rounds = ("getNumber (_x >> 'solar_60th_wristRocket_round') == 1" configClasses (configFile >> "CfgWeapons")) apply {configName _x};
_rounds = ["solar_60th_WristRocket_Ammo"] + (_rounds - ["solar_60th_WristRocket_Ammo"]);
solar_60th_wristRocket_rounds = _rounds;
_rounds
