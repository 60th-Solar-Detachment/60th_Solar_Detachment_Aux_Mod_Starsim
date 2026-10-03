// cTab - Commander's Tablet with FBCB2 Blue Force Tracking
// Battlefield tablet to access real time intel and blue force tracker.
// By - Riouken
// http://forums.bistudio.com/member.php?64032-Riouken
// You may re-use any of this work as long as you provide credit back to me.

// define vehicles that have FBCB2 monitor and broadcast it
if (isArray (configFile >> "cTab_settings" >> "cTab_vehicleClass_has_FBCB2")) then {
	cTab_vehicleClass_has_FBCB2_server = getArray (configFile >> "cTab_settings" >> "cTab_vehicleClass_has_FBCB2");
} else {
	cTab_vehicleClass_has_FBCB2_server = ["MRAP_01_base_F","MRAP_02_base_F","MRAP_03_base_F","Wheeled_APC_F","Tank","Truck_01_base_F","Truck_03_base_F"];
};
publicVariable "cTab_vehicleClass_has_FBCB2_server";

// define vehicles that have TAD  and broadcast it
if (isArray (configFile >> "cTab_settings" >> "cTab_vehicleClass_has_TAD")) then {
	cTab_vehicleClass_has_TAD_server = getArray (configFile >> "cTab_settings" >> "cTab_vehicleClass_has_TAD");
} else {
	cTab_vehicleClass_has_TAD_server = ["Helicopter","Plane"];
};
publicVariable "cTab_vehicleClass_has_TAD_server";

// define items that have a helmet camera and broadcast it
if (isArray (configFile >> "cTab_settings" >> "cTab_helmetClass_has_HCam")) then {
	cTab_helmetClass_has_HCam_server = getArray (configFile >> "cTab_settings" >> "cTab_helmetClass_has_HCam");
} else {
	cTab_helmetClass_has_HCam_server = ["H_HelmetB_light","H_Helmet_Kerry","H_HelmetSpecB","H_HelmetO_ocamo","BWA3_OpsCore_Fleck_Camera","BWA3_OpsCore_Schwarz_Camera","BWA3_OpsCore_Tropen_Camera","solar_60th_Helmet_Phase1","solar_60th_Helmet_Phase2","solar_60th_Helmet_Airborne","solar_60th_Helmet_ARC","solar_60th_Helmet_ARF","solar_60th_Helmet_BARC","solar_60th_Helmet_Engineer","solar_60th_Helmet_Pilot","solar_60th_Helmet_Tanker"];
};
publicVariable "cTab_helmetClass_has_HCam_server";

cTab_userMarkerLists = [];
cTab_userMarkerTransactionId = -1;

[] spawn {
	waitUntil {time > 0};
	sleep .1;
	
	while {true} do {
		["cTab_updatePulse"] call CBA_fnc_globalEvent;
		sleep 30;
	};
};
