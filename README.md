<div align="center">

<img src=".github/logo.png" alt="60th Solar Detachment" width="220">

# 60th Solar Detachment Aux Mod

The unit's own kit, all in one place.

![Arma 3](https://img.shields.io/badge/Arma%203-Aux%20Mod-2b2b2b?style=flat-square)
![Version](https://img.shields.io/badge/version-1.7.1-4c7cc4?style=flat-square)
![Built with HEMTT](https://img.shields.io/badge/built%20with-HEMTT-e0772d?style=flat-square)
![License](https://img.shields.io/badge/license-APL--SA-5a9e5a?style=flat-square)

</div>

---

This is the aux mod we run for the **60th Solar Detachment**. It gives us our own armour, helmets and gear, a set of weapons with attachments set up the way we want them, and a few toys like the ARC wrist rocket. Everything is grouped in ACE Arsenal Extended, so you pick one item and switch between the variants, not scroll through fifty copies of the same helmet.

## What's in it

**Main menu**
- Branded 60th Solar Detachment background and logo
- One-click connection button for the unit's Arma 3 server

**Arsenal**
- Placeable `[60th] Arsenal` crate under *[60th] Solar Detachment - Supplies > Crates*
- ACE interaction menus for ARC, Airborne, ARF, Combat Engineer, Medic, Marksman and CQC kits
- Engineer, medic, pilot and reset permission actions
- Item whitelist and kits maintained entirely in the aux mod
- The same restricted item list applies in singleplayer, hosted multiplayer and on dedicated servers
- Edit items directly in `addons/arsenal/functions/fn_getArsenalItems.sqf` and kits in the corresponding `fn_get*DefaultLoadout.sqf` files

**Vehicle spawners**
- Placeable `[60th] Air Vehicle Spawner` and `[60th] Ground Vehicle Spawner` terminals under *[60th] Solar Detachment - Spawners > Terminals*, in Eden and Zeus
- ACE interact > **Open Vehicle Spawner** lists every 60th vehicle of that kind, with a preview, crew, passengers, top speed and armament. New 60th vehicles show up by themselves.
- Vehicles go on the first clear `[60th] Air/Ground Spawn Pad` synced to the terminal in Eden, or pads nearby if none are synced (Zeus), or in front of the terminal if there are no pads. Wrecks on a pad are cleared, anything alive blocks it.
- Each pad has a **Pad Radius** attribute (Air 15 m, Ground 12 m by default) and only takes vehicles that fit. In Eden every pad draws its radius as a ring on the ground (blue Air, green Ground, red if it overlaps another pad) with an arrow for the way vehicles will face and how many vehicles fit, e.g. `AIR PAD 15 m fits 6/7`
- **Despawn Mine** removes the last vehicle you spawned that nobody is in
- Cooldown, vehicles per terminal and pad search radius are server settings in Configure Addons → 60th Solar Detachment → Vehicle Spawners

**Zeus**

- Activates only loaded 60th addons whose `CfgPatches` names start with `solar_60th_` and makes their Zeus-visible assets available to every Game Master
- Extends the Game Master module's existing addon list with the 60th addons, including when the module uses *Scenario Addons* or *None*; other addon permissions and the module's addon mode are preserved
- Applies at mission start and to Game Master modules created later; no arsenal crate needs to be placed
- The empty supply category has a different display name from the BLUFOR faction so Zeus Enhanced's empty-tree decluttering keeps the arsenal visible
- Requires the aux mod on the server; the server RPT reports `[60th Zeus] Enabled ... 60th addons ...`

**Armour and helmets**
All built on Wolfpack Studios' models, in our own textures.
- ARC, Airborne and Reservist armour (Base, Medic and Engineer, plus Reservist NCO and Dawn's custom), all in one **Uniforms** entry in the arsenal
- Phase 1, Phase 2, Airborne, ARC, ARF, BARC, Engineer, Pilot, Tanker and Reservist helmets, all in one **Helmets** entry in the arsenal. Every helmet runs the 60th HUD. Medic helmets have the Med Scanner, engineer helmets the Mine Detector, and Dawn's has the Squad Lead Panel.
- The HUD's Status panel shows your SR and LR radio channels, lights up TX while you transmit and RX when someone else is on your channel, and shows the airborne condition on Airborne helmets

**Gear**
- **Vests:** SL Vest, Suspenders, Vest 1 and Pouches (universal, level 2), Squad Bag (Airborne, level 1), ARC Vest (level 3), Command Pauldron (level 2), and the ARF Kama and Modular Vest (level 2, 30 lb)
- **Backpacks:** Engineer Backpack, CT Backpack, CT LR Backpack and Base Backpack (universal), ARC Backpack, ARF Mini LR and ARF LR, and the JT-12 Jetpack (Billeted, Cadet, BPR, Engineer and ARF) and Dawn's Jetpack, which fly on the Centurios Jetpack System. All carry 50 lb, except the Mini LR, ARF LR and JT-12 (ARF) at 150 lb and the Engineer Backpack and JT-12 (Engineer) at 200 lb. The Engineer Backpack, CT LR Backpack, ARC Backpack, Mini LR, ARF LR and jetpacks are long-range radios if you run TFAR.
- **Members' customs** have their own "Custom ..." entry on each arsenal tab, sorted into ARF, ARC, Airborne and Droids
- **No fall damage with a jetpack:** wearing any 60th jetpack means you never take damage from landing or falling. You can still be shot on the way down.
- **Facewear:** ARF Flap, Commander Visors 1 and 2, Rangefinder, and the P1 Visor up or down
- **NVGs:** NVG Chip, P2 NVG Visor, Rangefinder and Heavy Visors 1 and 2, all with night vision and thermal

**Weapons**

| Role | Weapons |
|---|---|
| Basic | DC-15S, DC-15A, DC-15C |
| ARC | Westar-M5 |
| ARF | Firepuncher, NT-242 |
| TL/SL | DC-15S, DC-15A, DC-15C, Westar-M5 and DP-23 with grenade launchers |
| CQC | DP-23, Scattergun |
| Marksman | Valken 38X, DC-15X, DC-15LE |
| Fire Support | Z-6, DC-15L, T-21 |
| Sidearms | DC-17S, DC-17S Dual, DC-15SA, Clone Knife, Vibro Knife |
| Launchers | RPS-6 Disposable (Basic), PLX-1 (2 per platoon), HH-12, RPS-6 Reloadable and RPS-6 HP (Anti-Tank qualified) |

Attachments are restricted on purpose. For example, most rifles take the RRI Holo scopes, the marksman rifles take the Holo-DMS, and the Z-6 takes nothing at all.

**ARC wrist rocket**
- Built into the **ARC Vest**. Put it on and you've got one rocket loaded.
- Fire it with a keybind and it goes wherever you're looking, with a quiet launcher thump
- Grab **Wrist Rocket Ammo** from the arsenal to reload through ACE self-interaction. One rocket per load.

**Two primary weapons**
- Carry a second primary on your back and swap between them with a keybind
- Pick where each stowed weapon sits (back, side, front and more) in Configure Addons → 60th Solar Detachment → Two Primary Weapons
- Admins can whitelist or blacklist which weapons can be carried as a second primary in the same settings

## Controls

| What | How |
|---|---|
| Fire wrist rocket | **Ctrl+R** (change it in Configure Addons → 60th Solar Detachment) |
| Load / unload wrist rocket | ACE self-interaction → Equipment |
| Swap primary weapons | **4** (change it in Configure Addons → 60th Solar Detachment), or the Switch button in ACE Arsenal |

## Required mods

Subscribe to all of these, or the mod won't load:

- [CBA_A3](https://steamcommunity.com/sharedfiles/filedetails/?id=450814997)
- [ACE3](https://steamcommunity.com/sharedfiles/filedetails/?id=463939057)
- [ACE3 Arsenal Extended - Core](https://steamcommunity.com/sharedfiles/filedetails/?id=2522638637)
- [3AS (Beta Test)](https://steamcommunity.com/sharedfiles/filedetails/?id=2058554822)
- [Legion Studios: Core](https://steamcommunity.com/sharedfiles/filedetails/?id=2162749089)
- [Indecisive Armoury - Star Wars](https://steamcommunity.com/sharedfiles/filedetails/?id=2939850574)
- [Just Like The Simulations - The Great War](https://steamcommunity.com/sharedfiles/filedetails/?id=1940589429)
- [Improved Melee System](https://steamcommunity.com/sharedfiles/filedetails/?id=2291129343)
- [Wolfpack Studios Core](https://steamcommunity.com/sharedfiles/filedetails/?id=3388121219)
- [Centurios Jetpack System](https://steamcommunity.com/sharedfiles/filedetails/?id=3831587277)
- [Rowdy Rodent Industries - Core](https://steamcommunity.com/sharedfiles/filedetails/?id=3820531993)
- [Rowdy Rodent Industries - Armoury](https://steamcommunity.com/sharedfiles/filedetails/?id=3827764330)
- [StarForge Armory](https://steamcommunity.com/sharedfiles/filedetails/?id=3020930712)
- [Shadow Legion Armory - Starwars](https://steamcommunity.com/sharedfiles/filedetails/?id=2975351834)
- [WebKnight Droids](https://steamcommunity.com/sharedfiles/filedetails/?id=2567352444)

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

The third-party models and base assets belong to their creators: **3AS**, **Legion Studios**, **Indecisive Armoury**, **Wolfpack Studios**, **Rowdy Rodent Industries**, **StarForge Armory**, **Shadow Legion Armory**, **JLTS**, **WebKnight** and **Centurios Jetpack System**. The Star Wars cTab is ported from **cTab Star Wars Edit** with its owner's permission, based on **cTab** by Gundy, Riouken and Raspu. The AUX mod adds our configs and retextures. Go give the original mod creators some love.

Made by Caleb and NiklasKy for the 60th Solar Detachment.

## License

[Arma Public License Share Alike (APL-SA)](LICENSE)
