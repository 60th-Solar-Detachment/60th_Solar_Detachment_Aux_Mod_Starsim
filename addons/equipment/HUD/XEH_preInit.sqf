/*
 * 60th HUD addon options. Every setting is per player (client side), found under
 * Addon Options > 60th Solar Detachment > HUD.
 */
private _category = ["60th Solar Detachment", "HUD"];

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

[
    "solar_60th_hud_compassY", "SLIDER",
    ["Compass Position Y", "Distance from the top edge of the screen (0 = top, 1 = bottom)."],
    _category, [0, 1, 0.01, 2], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_compassWidth", "SLIDER",
    ["Compass Width", "Width as a share of the screen width."],
    _category, [0.2, 0.8, 0.4, 2], 0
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

[
    "solar_60th_hud_radarX", "SLIDER",
    ["Radar Position X", "Distance from the left edge of the screen (0 = left, 1 = right). Kept on screen if it would run off the right edge."],
    _category, [0, 1, 0.01, 2], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_radarY", "SLIDER",
    ["Radar Position Y", "Distance from the top edge of the screen (0 = top, 1 = bottom)."],
    _category, [0, 1, 0.74, 2], 0
] call CBA_fnc_addSetting;

// Weapon
[
    "solar_60th_hud_weapon", "CHECKBOX",
    ["Weapon Panel", "Weapon, fire mode, ammo, magazines, zeroing and grenades."],
    _category, true, 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_weaponX", "SLIDER",
    ["Weapon Panel Position X", "Distance from the left edge of the screen (0 = left, 1 = right). Kept on screen if it would run off the right edge."],
    _category, [0, 1, 0.8, 2], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_weaponY", "SLIDER",
    ["Weapon Panel Position Y", "Distance from the top edge of the screen (0 = top, 1 = bottom)."],
    _category, [0, 1, 0.01, 2], 0
] call CBA_fnc_addSetting;

// Camera feed
[
    "solar_60th_hud_camWidth", "SLIDER",
    ["Camera Feed Width", "Width of the helmet cam feed in the bottom right corner, as a share of the screen width."],
    _category, [0.1, 0.4, 0.19, 2], 0
] call CBA_fnc_addSetting;

// Colours
[
    "solar_60th_hud_colorBackground", "COLOR",
    ["Background Colour", "Panel background colour and transparency."],
    _category, [0.08, 0.08, 0.08, 0.7], 0
] call CBA_fnc_addSetting;

[
    "solar_60th_hud_colorAccent", "COLOR",
    ["Accent Colour", "Strips, lines, ticks and highlights."],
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
    "solar_60th_hud_colorWarning", "COLOR",
    ["Warning Colour", "Low ammo, and squad members who are down."],
    _category, [0.9, 0.2, 0.2], 0
] call CBA_fnc_addSetting;
