/* Adds the local 60th ACE actions and registers the box for snapshot updates. */

params [["_target", objNull, [objNull]]];

if (!hasInterface || {isNull _target}) exitWith {false};

_target lockInventory true;

if (!isNil "ace_dragging_fnc_setDraggable") then
{
    [_target, false] call ace_dragging_fnc_setDraggable;
};

if (!isNil "ace_dragging_fnc_setCarryable") then
{
    [_target, false] call ace_dragging_fnc_setCarryable;
};

private _registeredBoxes = missionNamespace getVariable ["solar_60th_arsenal_registeredBoxes", []];
_registeredBoxes pushBackUnique _target;
missionNamespace setVariable ["solar_60th_arsenal_registeredBoxes", _registeredBoxes];

[_target] call solar_60th_fnc_configureArsenalBox;

if (_target getVariable ["solar_60th_arsenalActionsAdded", false]) exitWith {true};

private _canInteract =
{
    alive _target
    && {alive _player}
    && {[_player, _target, []] call ace_common_fnc_canInteractWith}
};

private _kitChildren =
{
    params ["_target", "_player", "_actionParams"];

    private _snapshot = missionNamespace getVariable ["solar_60th_arsenal_activeSnapshot", call solar_60th_fnc_getEmbeddedSnapshot];
    private _kits = (_snapshot get "arsenal") get "kits";
    private _children = [];

    {
        private _kitId = _x get "id";
        private _kitName = _x get "displayName";
        private _action =
        [
            format ["solar_60th_kit_%1", _kitId],
            _kitName,
            "",
            {[_actionParams, _player] call solar_60th_fnc_applyKit;},
            {
                alive _target
                && {alive _player}
                && {[_player, _target, []] call ace_common_fnc_canInteractWith}
            },
            {},
            _kitId
        ] call ace_interact_menu_fnc_createAction;

        _children pushBack [_action, [], _target];
    } forEach _kits;

    _children
};

private _kitsAction =
[
    "solar_60th_kits",
    "Kits",
    "",
    {},
    _canInteract,
    _kitChildren
] call ace_interact_menu_fnc_createAction;

[_target, 0, ["ACE_MainActions"], _kitsAction] call ace_interact_menu_fnc_addActionToObject;

private _permissionsAction =
[
    "solar_60th_permissions",
    "Permissions",
    "",
    {},
    _canInteract
] call ace_interact_menu_fnc_createAction;

[_target, 0, ["ACE_MainActions"], _permissionsAction] call ace_interact_menu_fnc_addActionToObject;

private _permissionActions =
[
    ["solar_60th_engineer_perms", "Engineer Perms", {[_player] call solar_60th_fnc_setEngineerPerms;}],
    ["solar_60th_medic_basic_perms", "Medic Basic", {[_player] call solar_60th_fnc_setMedicBasicPerms;}],
    ["solar_60th_medic_advanced_perms", "Medic Advanced", {[_player] call solar_60th_fnc_setMedicAdvancedPerms;}],
    ["solar_60th_pilot_perms", "Pilot Perms", {[_player] call solar_60th_fnc_setPilotPerms;}],
    ["solar_60th_reset_perms", "Reset Perms", {[_player] call solar_60th_fnc_resetPerms;}]
];

{
    _x params ["_actionId", "_displayName", "_statement"];
    private _action =
    [
        _actionId,
        _displayName,
        "",
        _statement,
        _canInteract
    ] call ace_interact_menu_fnc_createAction;

    [_target, 0, ["ACE_MainActions", "solar_60th_permissions"], _action] call ace_interact_menu_fnc_addActionToObject;
} forEach _permissionActions;

_target setVariable ["solar_60th_arsenalActionsAdded", true];
diag_log format ["[60th Arsenal] ACE actions added and physical inventory disabled locally on %1.", _target];
true
