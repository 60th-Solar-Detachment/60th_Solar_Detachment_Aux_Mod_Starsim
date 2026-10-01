/*
 * Starts the Med Scanner HUD loop and the casualty marker drawing, and registers the keybinds. Runs on postInit.
 * The keybinds have no default key, players can bind them under Controls > Addon Options > 60th Solar Detachment.
 */
if (!hasInterface) exitWith {};

solar_60th_medScanner_hidden = false;
solar_60th_medScanner_nextUpdate = 0;
solar_60th_medScanner_markerList = [];
solar_60th_medScanner_priority = objNull;
// KAT Advanced Medical adds airway, breathing, rhythm and temperature readings when it's loaded
solar_60th_medScanner_kat = isClass (configFile >> "CfgPatches" >> "kat_main");

[
    "60th Solar Detachment",
    "solar_60th_medScanner_toggle",
    ["Toggle Med Scanner HUD", "Shows or hides the squad medical panel while wearing a medic helmet as a medic or doctor"],
    {
        solar_60th_medScanner_hidden = !solar_60th_medScanner_hidden;
        solar_60th_medScanner_nextUpdate = 0; // refresh straight away
        true
    },
    ""
] call CBA_fnc_addKeybind;

[
    "60th Solar Detachment",
    "solar_60th_medScanner_open",
    ["Open Med Scanner", "Doctors only: opens the full scanner while wearing a medic helmet. Pick a squad member and see everything wrong with them. Press again to close"],
    {
        [] call solar_60th_fnc_medScannerOpen
    },
    ""
] call CBA_fnc_addKeybind;

// Checked every frame but only refreshes at the interval set in the addon options
[{
    if (diag_tickTime < solar_60th_medScanner_nextUpdate) exitWith {};
    solar_60th_medScanner_nextUpdate = diag_tickTime + solar_60th_medScanner_interval;
    call solar_60th_fnc_medScannerUpdate;
}, 0] call CBA_fnc_addPerFrameHandler;

// Casualty markers: the update fills solar_60th_medScanner_markerList with [unit, colour, label] while the HUD is up.
// Arrows at the screen edge point to casualties off screen, and critical markers pulse
addMissionEventHandler ["Draw3D", {
    if (solar_60th_medScanner_markerList isEqualTo []) exitWith {};
    private _camera = positionCameraToWorld [0, 0, 0];
    private _pulse = 0.6 + 0.4 * sin (diag_tickTime * 360);
    private _critical = solar_60th_medScanner_colorCritical select [0, 3];
    {
        _x params ["_member", "_color", "_label"];
        if (!isNull _member && {alive _member}) then {
            private _pos = (_member modelToWorldVisual (_member selectionPosition "spine3")) vectorAdd [0, 0, 0.5];
            if ((_color select [0, 3]) isEqualTo _critical) then {
                _color = _critical + [_pulse];
            };
            drawIcon3D [
                "\a3\ui_f\data\igui\cfg\actions\heal_ca.paa", _color, _pos, 0.7, 0.7, 0,
                format ["%1  %2m", _label, round (_camera distance _pos)], 2, 0.03, "RobotoCondensedBold", "center", true
            ];
        };
    } forEach solar_60th_medScanner_markerList;
}];
