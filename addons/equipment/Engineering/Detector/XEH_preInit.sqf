/*
 * Mine Detector addon options, under Addon Options > 60th Solar Detachment > Mine Detector.
 * Range, cone, memory and identification are server settings so everyone plays by the same rules.
 * Everything else is per player (client side). Position and width are set in Options > Game > Layout.
 */
private _category = ["60th Solar Detachment", "Mine Detector"];

// Server
[
    "solar_60th_mineDetector_range", "SLIDER",
    ["Range", "How far ahead the detector picks up mines and explosives (metres)."],
    _category, [5, 50, 20, 0], 1
] call CBA_fnc_addSetting;

[
    "solar_60th_mineDetector_cone", "SLIDER",
    ["Sweep Cone", "Width of the detection cone in front of you (degrees). 360 picks up everything around you."],
    _category, [30, 360, 120, 0], 1
] call CBA_fnc_addSetting;

[
    "solar_60th_mineDetector_memory", "SLIDER",
    ["Contact Memory", "How long a contact stays marked after it leaves the cone (seconds). 0 only shows what's in the cone."],
    _category, [0, 300, 60, 0], 1
] call CBA_fnc_addSetting;

[
    "solar_60th_mineDetector_identify", "CHECKBOX",
    ["Identify Contacts", "Show what the nearest contact is (e.g. APERS Mine). Off shows it as an unknown contact."],
    _category, true, 1
] call CBA_fnc_addSetting;

// Client
[
    "solar_60th_mineDetector_dangerClose", "SLIDER",
    ["Danger Close", "Contacts closer than this (metres) turn the HUD red."],
    _category, [1, 10, 3, 1], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_mineDetector_textSize", "SLIDER",
    ["Text Size", "Text size multiplier."],
    _category, [0.5, 2, 1, 2], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_mineDetector_colorBackground", "COLOR",
    ["Background Colour", "Panel background colour and transparency."],
    _category, [0.08, 0.08, 0.08, 0.7], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_mineDetector_colorAccent", "COLOR",
    ["Accent Colour", "Corner brackets, header tab, scope lines, sweep and signal meter."],
    _category, [0.85, 0.52, 0.17, 1], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_mineDetector_colorHeader", "COLOR",
    ["Header Colour", "Colour of MINE DETECTOR, labels and range marks."],
    _category, [0.95, 0.72, 0.45], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_mineDetector_colorContact", "COLOR",
    ["Contact Colour", "Contacts in the cone."],
    _category, [1, 0.35, 0.1], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_mineDetector_colorDanger", "COLOR",
    ["Danger Colour", "Danger close contacts and the danger close warning."],
    _category, [0.9, 0.2, 0.2], 0
] call CBA_fnc_addSetting;
