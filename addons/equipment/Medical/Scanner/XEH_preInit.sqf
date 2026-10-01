/*
 * Med Scanner addon options. Every setting is per player (client side), found under
 * Addon Options > 60th Solar Detachment > Med Scanner. Position and width are set in Options > Game > Layout.
 */
private _category = ["60th Solar Detachment", "Med Scanner"];

[
    "solar_60th_medScanner_enabled", "CHECKBOX",
    ["Show HUD", "Show the squad medical panel while wearing a medic helmet as a medic (basic) or doctor (advanced)."],
    _category, true, 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_textSize", "SLIDER",
    ["Text Size", "Text size multiplier."],
    _category, [0.5, 2, 1, 2], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_interval", "SLIDER",
    ["Update Interval", "Seconds between refreshes. Lower is more responsive."],
    _category, [0.25, 3, 0.5, 2], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_sort", "LIST",
    ["Sort", "Squad order keeps everyone in place. Most urgent first puts critical, then injured, at the top."],
    _category, [[0, 1], ["Squad order", "Most urgent first"], 1], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_details", "CHECKBOX",
    ["Show Vitals", "Time down, blood, heart rate, SpO2 and what's wrong (rhythm, CPR, airway, pneumothorax, bleeding, tourniquet time, fractures) under injured and critical members."],
    _category, true, 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_markers", "CHECKBOX",
    ["Casualty Markers", "Show a marker over injured and critical squad members, with an arrow at the screen edge when they're off screen."],
    _category, true, 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_markerRange", "SLIDER",
    ["Casualty Marker Range", "Casualties further away than this (metres) get no marker."],
    _category, [25, 1000, 300, 0], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_colorBackground", "COLOR",
    ["Background Colour", "Panel background colour and transparency."],
    _category, [0.08, 0.08, 0.08, 0.7], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_colorAccent", "COLOR",
    ["Accent Colour", "Corner brackets, header tab, header band and your own row."],
    _category, [0.85, 0.52, 0.17, 1], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_colorHeader", "COLOR",
    ["Header Colour", "Colour of MED SCAN, the callsign, row numbers, distances and the footer."],
    _category, [0.95, 0.72, 0.45], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_colorName", "COLOR",
    ["Name Colour", "Colour of squad member names."],
    _category, [0.87, 0.87, 0.87], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_colorOK", "COLOR",
    ["OK Colour", "Not bleeding and not unconscious. Also the colour of the OK count in the header."],
    _category, [0.35, 0.85, 0.35], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_colorInjured", "COLOR",
    ["Injured Colour", "Bleeding, lost over 15% blood, a broken limb, or a tourniquet on. Needs medical attention."],
    _category, [0.95, 0.8, 0.2], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_colorCritical", "COLOR",
    ["Critical Colour", "Unconscious or in cardiac arrest. Needs immediate attention."],
    _category, [0.9, 0.2, 0.2], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_medScanner_colorKIA", "COLOR",
    ["KIA Colour", "Killed in action. Pure black is hard to read on a dark background."],
    _category, [0.35, 0.35, 0.35], 0
] call CBA_fnc_addSetting;
