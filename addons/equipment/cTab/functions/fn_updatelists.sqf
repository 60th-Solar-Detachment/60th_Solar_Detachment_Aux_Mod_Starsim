/*
	Name: cTab_fnc_updateLists
	
	Author(s):
		Gundy, Riouken

	Description:
		Update lists of cTab units and vehicles
		Lists updated:
			cTabBFTmembers
			cTabBFTgroups
			cTabBFTvehicles
			cTabUAVlist
			cTabHcamlist
		
		List format (all except cTabHcamlist):
			Index 0: Unit object
			Index 1: Path to icon A
			Index 2: Path to icon B (either group size or wingmen)
			Index 3: Text to display
			Index 4: String of group index
	
	Parameters:
		NONE
	
	Returns:
		BOOLEAN - Always TRUE
	
	Example:
		call cTab_fnc_updateLists;
*/

private ["_playerEncryptionKey"];

private _cTabBFTmembers = []; // members of player's group
private _cTabBFTgroups = []; // other groups
private _cTabBFTvehicles = []; // all vehicles
private _cTabUAVlist =  []; // all remote controllable UAVs
private _cTabHcamlist = [];  // units with a helmet cam

private _validSides = call cTab_fnc_getPlayerSides;

private _playerVehicle = vehicle cTab_player;
private _playerGroup = group cTab_player;

/*
cTabBFTmembers --- GROUP MEMBERS
*/
{
	if ((_x != cTab_player) && {[_x,["ItemcTab","ItemAndroid","ItemMicroDAGR"]] call cTab_fnc_checkGear}) then {
		_cTabBFTmembers pushBack [_x,_x call cTab_fnc_getInfMarkerIcon,"",name _x,str([_x] call CBA_fnc_getGroupIndex)];
	};
} forEach units cTab_player;

/*
cTabBFTgroups --- GROUPS
Groups on our side that player is not a member of. Use the leader for positioning if he has a Tablet or Android.
Else, search through the group and use the first member we find equipped with a Tablet or Android for positioning.
*/
{
	if ((side _x in _validSides) && {_x != _playerGroup}) then {
		_leader = objNull;
		call {
			if ([leader _x,["ItemcTab","ItemAndroid"]] call cTab_fnc_checkGear) exitWith {_leader = leader _x;};
			{
				if ([_x,["ItemcTab","ItemAndroid"]] call cTab_fnc_checkGear) exitWith {_leader = _x;};
			} forEach units _x;
		};
		if !(isNull _leader) then {
			_groupSize = count units _x;
			_sizeIcon = call {
				if (_groupSize <= 3) exitWith {"\A3\ui_f\data\map\markers\nato\group_0.paa"};
				if (_groupSize <= 9) exitWith {"\A3\ui_f\data\map\markers\nato\group_1.paa"};
				"\A3\ui_f\data\map\markers\nato\group_2.paa"
			};
			_cTabBFTgroups pushBack [_leader,"\A3\ui_f\data\map\markers\nato\b_inf.paa",_sizeIcon,groupId _x,""];
		};
	};
} forEach allGroups;

/*
cTabBFTvehicles --- VEHICLES
Vehciles on our side, that are not empty and that player is not sitting in.
*/
{
	if ((side _x in _validSides) && {crew _x isNotEqualTo []} && {_x != _playerVehicle}) then {
		_groupID = "";
		_name = "";
		_customName = _x getVariable ["cTab_groupId",""];
		call {
			if (_customName isNotEqualTo "") exitWith {
				_name = _customName;
			};
			if (group _x == _playerGroup) then {
				_groupID = str([_x] call CBA_fnc_getGroupIndex)
			};
			_name = groupId group _x;
		};
		_iconA = "";
		_iconB = "";
		call {
			if (_x isKindOf "MRAP_01_base_F") exitWith {_iconA = "\z\solar_60th\addons\equipment\cTab\img\b_mech_inf_wheeled.paa";};
			if (_x isKindOf "MRAP_02_base_F") exitWith {_iconA = "\z\solar_60th\addons\equipment\cTab\img\b_mech_inf_wheeled.paa";};
			if (_x isKindOf "MRAP_03_base_F") exitWith {_iconA = "\z\solar_60th\addons\equipment\cTab\img\b_mech_inf_wheeled.paa";};
			if (_x isKindOf "Wheeled_APC_F") exitWith {_iconA = "\z\solar_60th\addons\equipment\cTab\img\b_mech_inf_wheeled.paa";};
			if (_x isKindOf "Truck_F" && {getNumber (configOf _x >> "transportSoldier") > 2}) exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_motor_inf.paa";};
			if (_x isKindOf "Truck_F") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_support.paa";};
			if (_x isKindOf "Car_F") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_motor_inf.paa";};
			if (_x isKindOf "UAV") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_uav.paa";};
			if (_x isKindOf "UAV_01_base_F") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_uav.paa";};
			if (_x isKindOf "Helicopter") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_air.paa"; _iconB = "\z\solar_60th\addons\equipment\cTab\img\icon_air_contact_ca.paa";};
			if (_x isKindOf "Plane") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_plane.paa"; _iconB = "\z\solar_60th\addons\equipment\cTab\img\icon_air_contact_ca.paa";};
			if (_x isKindOf "Tank" && {getNumber (configOf _x >> "transportSoldier") > 6}) exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_mech_inf.paa";};
			if (_x isKindOf "MBT_01_arty_base_F") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_art.paa";};
			if (_x isKindOf "MBT_01_mlrs_base_F") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_art.paa";};
			if (_x isKindOf "MBT_02_arty_base_F") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_art.paa";};
			if (_x isKindOf "Tank") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_armor.paa";};
			if (_x isKindOf "StaticMortar") exitWith {_iconA = "\A3\ui_f\data\map\markers\nato\b_mortar.paa";};
		};
		call {
			if (_iconA isEqualTo "" && {!(_x isKindOf "Static")} && {!(_x isKindOf "StaticWeapon")}) then {_iconA = "\A3\ui_f\data\map\markers\nato\b_unknown.paa";};
			if (_iconA isEqualTo "") exitWith {};
			_cTabBFTvehicles pushBack [_x,_iconA,_iconB,_name,_groupID];
		};
	};
} forEach vehicles;

/*
cTabUAVlist --- UAVs
*/
{
	if (side _x in _validSides) then {
		_cTabUAVlist pushBack _x;
	};
} forEach allUnitsUAV;

/*
cTabHcamlist --- HELMET CAMS
Units on our side, that have either helmets that have been specified to include a helmet cam, or ItemCTabHCAM in their inventory.
*/
{
	if (side _x in _validSides) then {
		if (headgear _x in cTab_helmetClass_has_HCam || {[_x,["ItemcTabHCam"]] call cTab_fnc_checkGear}) then {
			_cTabHcamlist pushBack _x;
		};
	};
} forEach allUnits;

// array to hold interface update commands
private _updateInterface = [];

// replace the global list arrays in the end so that we avoid them being empty unnecessarily
cTabBFTmembers = [] + _cTabBFTmembers;
cTabBFTgroups = [] + _cTabBFTgroups;
cTabBFTvehicles = [] + _cTabBFTvehicles;
if (cTabUAVlist isNotEqualTo _cTabUAVlist) then {
	cTabUAVlist = [] + _cTabUAVlist;
	_updateInterface pushBack ["uavListUpdate",true];
};
if (cTabHcamlist isNotEqualTo _cTabHcamlist) then {
	cTabHcamlist = [] + _cTabHcamlist;
	_updateInterface pushBack ["hCamListUpdate",true];
};

// call interface updates
if (_updateInterface isNotEqualTo []) then {
	[_updateInterface] call cTab_fnc_updateInterface;
};

true
