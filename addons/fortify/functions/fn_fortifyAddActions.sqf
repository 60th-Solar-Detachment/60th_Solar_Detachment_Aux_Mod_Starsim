/*
 * Replaces the insertChildren of ACE's Fortify self-action. Takes ACE's own menu, applies our labels, and moves the
 * logistics categories into a Logistics submenu that only appears near a logistics vehicle.
 *
 * Arguments:
 * 0: Player <OBJECT>
 *
 * Return Value:
 * Actions <ARRAY>
 */
params ["_player"];

private _side = side group _player;
private _infiniteBudget = ([_side] call ace_fortify_fnc_getBudget) == -1;
private _actions = [_player] call ace_fortify_fnc_addActions;

// Each entry is [action, children, target]; objects are named by classname, categories by category name
private _relabel = {
    {
        _x params ["_action", "_children"];
        private _id = toLower (_action select 0);
        private _label = (solar_60th_fortify_objects getOrDefault [_id, []]) param [1, ""];
        if (_label != "") then {
            if (!_infiniteBudget) then {
                _label = format ["$%1 - %2", [_side, _action select 0] call ace_fortify_fnc_getCost, _label];
            };
            _action set [1, _label];
        } else {
            // A category: ACE lower-cases its name, so back to how objects.hpp writes it
            private _category = solar_60th_fortify_categories getOrDefault [_id, ""];
            if (_category != "") then {_action set [1, _category]};
        };
        _children call _relabel;
    } forEach _this;
};
_actions call _relabel;

private _logistics = _actions select {((_x select 0) select 0) in solar_60th_fortify_logisticsCategories};
_actions = _actions select {!(((_x select 0) select 0) in solar_60th_fortify_logisticsCategories)};

if (_logistics isNotEqualTo [] && {[_player] call solar_60th_fnc_fortifyNearLogistics}) then {
    private _action = ["solar_60th_fortifyLogistics", "Logistics", "", {}, {true}] call ace_interact_menu_fnc_createAction;
    _actions pushBack [_action, _logistics, _player];
};

_actions
