<div align="center">

<img src=".github/logo.png" alt="60th Solar Detachment" width="220">

# 60th Solar Detachment Aux Mod

The unit's own kit, all in one place.

![Arma 3](https://img.shields.io/badge/Arma%203-Aux%20Mod-2b2b2b?style=flat-square)
![Version](https://img.shields.io/badge/version-1.0.0-4c7cc4?style=flat-square)
![Built with HEMTT](https://img.shields.io/badge/built%20with-HEMTT-e0772d?style=flat-square)
![License](https://img.shields.io/badge/license-APL--SA-5a9e5a?style=flat-square)

</div>

---

This is the aux mod we run for the **60th Solar Detachment**. It gives us our own armour, helmets and gear, plus a set of weapons with attachments set up the way we want them. Everything is grouped in ACE Arsenal Extended, so you pick one item and switch between the variants, not scroll through fifty copies of the same helmet.

## What's in it

**Main menu**
- Branded 60th Solar Detachment background and logo
- One-click connection button for the unit's Arma 3 server

**Database arsenal**
- Placeable `[60th SD] Arsenal` crate under *[60th] Solar Detachment > Crates*
- ACE interaction menus for ARC Default and ABN Default kits
- Engineer, medic, pilot and reset permission actions
- Server-provided item whitelist and kits with an unrestricted offline fallback

**Armour and helmets**
- ARC, Airborne and ARF clone armour
- Matching ARC, Airborne and ARF helmets
- Custom sets live under *Customs* in the arsenal. Dawn is currently the only one, under Airborne.

**Gear**
- **Vests:** Airborne, ARF and ARC Plates, each a step up in protection
- **Backpacks:** ARC Backpack, Airborne Jetpack, ARF Scout Pack and ARF Radiopack. All carry 50 lb, and the ARC pack and Jetpack are long-range radios if you run TFAR.
- **Facewear:** ARC Kama + Pauldron, and Airborne and ARF chest harnesses with or without a kama
- **NVGs:** Rangefinder, ARF Antenna, Macrobinoculars, P2 and ARC visors, and left, right or double headlamps

**Weapons**

| Role | Weapons |
|---|---|
| Rifles and carbines | DC-15A, DC-15S, DC-15C, Westar-M5 (all with GL versions) |
| Shotguns | Scattergun, DP-23 (+ GL) |
| Marksman | Valken 38X, Firepuncher, DC-15X |
| Heavy | Z-6, DC-15L |
| Sidearms | DC-17S, DC-17S Dual, DC-15SA |
| Launchers | RPS-6 (3AS disposable, HP and JLTS), PLX-1, HH-12 |

Attachments are restricted on purpose. For example, the DC-15LE scope only fits the DC-15A and DC-15L, and the Z-6 takes nothing at all.

## Required mods

Subscribe to all of these, or the mod won't load:

- [CBA_A3](https://steamcommunity.com/sharedfiles/filedetails/?id=450814997)
- [ACE3](https://steamcommunity.com/sharedfiles/filedetails/?id=463939057)
- [ACE3 Arsenal Extended - Core](https://steamcommunity.com/sharedfiles/filedetails/?id=2522638637)
- [3AS (Beta Test)](https://steamcommunity.com/sharedfiles/filedetails/?id=2058554822)
- [Legion Studios: Core](https://steamcommunity.com/sharedfiles/filedetails/?id=2162749089)
- [Indecisive Armoury - Star Wars](https://steamcommunity.com/sharedfiles/filedetails/?id=2939850574)
- [Just Like The Simulations - The Great War](https://steamcommunity.com/sharedfiles/filedetails/?id=1940589429)

TFAR is optional. You only need it for the backpack radios.

## Building it yourself

You'll need [HEMTT](https://github.com/BrettMayson/HEMTT). Then run one of these from the repo root:

```
hemtt check      # check the configs for errors
hemtt launch     # build and start Arma with all the required mods
hemtt release    # signed build and zip, output to releases/
```

<details>
<summary><b>Releasing a new version</b></summary>

<br>

1. Bump the version in `.hemtt/project.toml`
2. Commit, then tag it: `git tag v1.0.1`
3. Push the tag: `git push origin v1.0.1`

GitHub Actions builds the mod and attaches the zip to a new release. Every version is signed with a new key, so server admins need the `.bikey` from that release.

</details>

## Credits

The models and base assets belong to their creators: **3AS**, **Legion Studios**, **Indecisive Armoury** and **JLTS**. This mod only contains configs and our own retextures. Go give their mods some love.

Made by Caleb and NiklasKy for the 60th Solar Detachment.

## License

[Arma Public License Share Alike (APL-SA)](LICENSE)
