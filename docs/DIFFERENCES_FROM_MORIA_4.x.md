# Major Differences: Moria 1.10 (May 1984) vs. Moria 4.x / UMoria

If you are familiar with later **Moria 4.x** (4.0-4.87) or **UMoria 5.x**, Moria 1.10 is a dramatically earlier, simpler, and harsher game. Below is what is **NOT** in Moria 1.10 (based directly on the May 25, 1984 `moria.obj` binary).

---

## World, Town & Economy
- **No Town Level:** You do not start in a town. New characters spawn immediately on **Dungeon Level 1 (`Depth: 50 (feet)`)**. *(Note: `moria.obj` contains an unreachable `"Town level"` string stub in `prt_depth` and `"% - Bussiness doorway."` in `/`, showing the town was planned but not yet implemented in May 1984.)*

From [`source/include/wizard.inc`](https://github.com/dungeons-of-moria/vms-moria/blob/55058f595a810fb8576f898e76a4eb2937fa362c/source/include/wizard.inc):

```pascal
put_buffer('     V1.0  Dungeon Generator      - RAK',9,1);
put_buffer('           Character Generator    - RAK & JWT',10,1);
put_buffer('           Moria Module           - RAK',11,1);
put_buffer('           Miscellaneous          - RAK & JWT',12,1);
put_buffer('     V2.0  Town Level & Misc      - RAK',13,1);
```

- **Early dungeon generation** Dungeons have a chance to generate dead ends / no way out levels.  Softlocking you indefinitely.
- **No Up Staircases Spawn (Strictly One-Way Descent):** Although `up_stair` (`<`) and the `<` command exist in `moria.obj`, the dungeon generator (`cave_gen`) **only ever places down staircases (`>`)** (`place_stairs(2, randint(2) + 1, 3)`). You can never climb back up to a shallower level during normal play.
- **No Stores, Shopkeepers, or Buying/Selling:** There are no 6 town shops (General Store, Armory, Weaponsmith, Temple, Alchemist, Magic Shop), no store inventories, no haggling, and no way to buy food, potions, scrolls, ammo, or spellbooks. Everything you ever use must be looted from the dungeon.
- **Gold (`Au`) Cannot Be Spent:** Gold has no economic use; it only contributes to your final score (`exp + au + dun_level * 100`) on the Top Twenty list.
- **No Day/Night Cycle:** Without a town level, there is no town lighting/day-night transition or town NPCs (beggars, urchins, rogues, merchants).

## Victory & Endgame
- **No Balrog:** The Balrog does not exist anywhere in the creature table.
- **No Win Condition or "Winner" Crown Screen:** There is no way to "win" Moria 1.10. The game is a pure endless dungeon crawl until death.
- **Lower Monster & Object Ceiling:** Moria 1.10 has **223 creatures** peaking at **Monster Level 30** (the toughest monsters are the **Ancient Multi-Hued Dragon** and **Emperor Lich**) and **366 objects**.

## Lighting & Fuel
- **No Torches, Brass Lanterns, or Flasks of Oil:** Light-source fuel items do not exist in Moria 1.10.
- **No Light Source Fuel Management or Refill (`F`) Command:** You always have a permanent 1-tile personal light radius around `@` that never burns out, and the Light equipment slot is unused.

## Missing Commands & Controls
- **No Rogue-like (`hjkl`) Keyset:** Only the numeric keypad (`1`–`9`, mapped to Arrow/Home/End/PgUp/PgDn in this port) is supported.
- **No Bash (`B`) Command:** You cannot bash stuck doors or shield-bash monsters.
- **No Jam / Spike Doors (`j`) Command (and No Iron Spikes):** You cannot jam doors shut to hold back pursuing monsters.
- **No Command Repeat Counts:** You cannot prefix commands with a repeat count (e.g., `20s`).
- **No Swap Weapon (`x`) Command:** Switching weapons requires `w` (Wear/Wield) directly from inventory.
- **No Full-Dungeon Map View (`M`) Command:** You cannot zoom out to view the entire dungeon floor on screen (only `P` to dump the map to a text file, or `L` to print your section/coordinates).
- **No Options Menu (`=`):** There is no in-game preferences/options screen (auto-pickup, prompt toggles, run-cut-corners, etc.).
- **No `Q` (Suicide) Command:** Quitting uses **`Ctrl+Y`**, which exits immediately without displaying a gravestone or recording a score.
- **Different Control Key Meanings:**
  - **`Ctrl+M`** repeats the last message (not `Ctrl+P`, which in 1.10 is the **Wizard Password** toggle).
  - **`Ctrl+Z`** saves and exits (not `Ctrl+X`).
  - **`Ctrl+V`** in Wizard mode restores a save file key into `MASTER.DAT`.

## Character Creation, Races & Equipment
- **No Half-Troll Race:** Only **7 races** exist (`Half Orc`, `Halfling`, `Gnome`, `Elf`, `Dwarf`, `Half Elf`, `Human`). Half-Troll was added in later versions.
- **No Character Background / History Generator:** There is no 4-line biographical history paragraph generated on your character sheet.
- **No Stat Re-Roll Loop at Creation:** Stats are rolled once automatically after picking race and sex; you cannot press `r` to keep re-rolling a character.
- **Only 10 Active Equipment Slots:** There is no separate Bow/Missile launcher slot (ranged launchers are wielded in the main weapon slot) and no active Light Source slot.

## Missing Items, Spells & Mechanics
- **No Word of Recall:** There are no Scrolls or Rods of Word of Recall (since there is no town to recall to).
- **No Rings of Speed or Rings of Searching:** Several iconic 4.x rings and items do not exist yet.
- **No Monster Memory Across Games:** Moria 1.10 does not track monster kill counts, discovered attacks, or recall descriptions between turns or games.
- **Simpler Acid Armor Damage (`minus_ac`):** Acid and corrosive gas damage the first worn armor piece checked in fixed priority order (`Body -> Shield -> Cloak -> Gloves -> Helm`) as long as `ac + toac > 0`, rather than picking randomly or honoring acid-proof armor flags.
- **Unlinked Room Generation Possible:** Moria 1.10's dungeon generator does not enforce a post-pass guaranteeing all rooms are connected to the stairs, so rare seeds can isolate a section (authentic to the May 1984 `moria.obj` generator).
- **VMS-Style Operating Hours (`HOURS.DAT`) & Anti-Cheat (`MASTER.DAT`):** Built directly into the game loop checks `HOURS.DAT` at startup and every 100 turns (closing the gates after 5 warnings unless in Wizard mode), and enforces permadeath by deleting save files on load and verifying a 70-character key in `MASTER.DAT`.
