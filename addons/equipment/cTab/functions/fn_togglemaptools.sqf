/*
 	Name: cTab_fnc_toggleMapTools
 	
 	Author(s):
		Gundy

 	Description:
		Toggle drawing of map tools
		
	
	Parameters:
		0: STRING - Name of uiNamespace variable for interface
 	
 	Returns:
		BOOLEAN - Draw map tools
 	
 	Example:
		cTabDrawMapTools = call cTab_fnc_toggleMapTools;
*/


private _displayName = _this select 0;
private _currentMapTools = [_displayName,"mapTools"] call cTab_fnc_getSettings;
private _newMapTools = !(_currentMapTools);
[_displayName,[["mapTools",_newMapTools]]] call cTab_fnc_setSettings;
_newMapTools
