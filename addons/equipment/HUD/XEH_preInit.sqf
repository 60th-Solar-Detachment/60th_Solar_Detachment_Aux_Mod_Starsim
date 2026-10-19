/*
 * 60th HUD addon options. Every setting is per player (client side), found under
 * Addon Options > 60th Solar Detachment > HUD. Positions, and the compass and camera feed widths, are set in
 * Options > Game > Layout (CfgUIGrids in config.cpp).
 */
private _category = ["60th Solar Detachment", "HUD"];

// Layout editor: "Custom" falls back to this preset for anything not moved yet, or every 60th box jumps to 0,0
if (profileNamespace getVariable ["solar_60thpresetDefault", ""] == "") then {profileNamespace setVariable ["solar_60thpresetDefault", "Arma3"]};

[
    "solar_60th_hud_enabled", "CHECKBOX",
    ["Show HUD", "Show the 60th HUD. The Toggle HUD key hides it for a moment without changing this."],
    _category, true, 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_scale", "SLIDER",
    ["Scale", "Size of every part of the HUD."],
    _category, [0.6, 1.6, 1, 2], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_hideVanilla", "CHECKBOX",
    ["Hide Vanilla Weapon Info", "Hide Arma's weapon and ammo info in the top right while the weapon panel is on."],
    _category, true, 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_hideDUI", "CHECKBOX",
    ["Hide DUI", "Hide DUI Squad Radar (radar, name list, line compass) while the 60th HUD is on. It comes back when the HUD is turned off."],
    _category, true, 0
] call CBA_fnc_addSetting;

// Compass
[
    "solar_60th_hud_compass", "CHECKBOX",
    ["Compass", "Heading tape across the top, with squad members and your map waypoint on it."],
    _category, true, 0
] call CBA_fnc_addSetting;

// Radar
[
    "solar_60th_hud_radar", "CHECKBOX",
    ["Squad Radar", "Heading-up radar of your squad with a squad list beside it."],
    _category, true, 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_radarRange", "SLIDER",
    ["Radar Range", "Metres from you to the edge of the radar. Squad members further out sit on the edge."],
    _category, [10, 300, 50, 0], 0
] call CBA_fnc_addSetting;

// Notifications
[
    "solar_60th_hud_notifications", "CHECKBOX",
    ["Status Panel", "Small panel above the squad radar: your SR and LR radio channels, plus the airborne condition set by the squad lead on Airborne helmets."],
    _category, true, 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_tfarHint", "CHECKBOX",
    ["TFAR Transmit Notification", "Keep TFAR's own transmitting notification while the Status panel is on. Off: the Status panel's TX row replaces it. TFAR's own setting for it still applies."],
    _category, false, 0
] call CBA_fnc_addSetting;

// Weapon
[
    "solar_60th_hud_weapon", "CHECKBOX",
    ["Weapon Panel", "Weapon, fire mode, ammo, magazines, zeroing and grenades."],
    _category, true, 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_weaponWidth", "SLIDER",
    ["Weapon Panel Width", "How wide the weapon panel is (left to right), on top of HUD Scale. Lower makes it narrower."],
    _category, [0.5, 1.5, 1, 2], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_weaponHeight", "SLIDER",
    ["Weapon Panel Height", "How tall the weapon panel is (bottom to top), on top of HUD Scale. Scales its text, spacing and ammo bar."],
    _category, [0.5, 1.5, 1, 2], 0
] call CBA_fnc_addSetting;

// Colours
[
    "solar_60th_hud_colorBackground", "COLOR",
    ["Background Colour", "Panel background colour and transparency."],
    _category, [0.08, 0.08, 0.08, 0.7], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_colorAccent", "COLOR",
    ["Accent Colour", "Corner brackets, header tabs, lines, ticks and highlights."],
    _category, [0.85, 0.52, 0.17, 1], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_colorHeader", "COLOR",
    ["Header Colour", "Labels and secondary text."],
    _category, [0.95, 0.72, 0.45], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_colorText", "COLOR",
    ["Text Colour", "Main text: names, weapon, ammo."],
    _category, [0.87, 0.87, 0.87], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_colorTX", "COLOR",
    ["Transmit (TX) Colour", "Status panel radio row while you're transmitting."],
    _category, [0.9, 0.2, 0.2], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_colorRX", "COLOR",
    ["Receive (RX) Colour", "Status panel radio row while someone else is transmitting on your channel."],
    _category, [0.3, 0.85, 0.4], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_colorWarning", "COLOR",
    ["Warning Colour", "Low ammo, and squad members who are down."],
    _category, [0.9, 0.2, 0.2], 0
] call CBA_fnc_addSetting;
