# Moria 1.10 — Modern Keyboard Controls Guide

This guide explains how to play **Moria 1.10** (`moria110.exe`) using a modern PC or laptop keyboard.

> **Important:** Commands are **case-sensitive** (`d` is **Drop**, while `Shift+D` is **Disarm**; `e` is **Equipment**, while `Shift+E` is **Eat**).
> Press **`Esc`** at almost any prompt to cancel without losing a turn.
> When **`- more -`** appears at the top of the screen, press **`Space`**, **`Enter`**, or **`Esc`** to continue.

---

## 1. Movement & Directions

Moria 1.10 uses an 8-directional grid. You can move with the **Numpad** (make sure **Num Lock** is **ON**), the **top-row number keys** (great for laptops without a numpad), or the **Arrow / Navigation keys**.

### Visual Layout

```text
   Numpad / Top-Row Numbers            Arrow & Navigation Keys
   ------------------------            -----------------------
       7     8     9                   Home     Up     PgUp
        \    |    /                      \      |      /
       4  -  5  -  6                   Left  -  5  -  Right
        /    |    \                      /      |      \
       1     2     3                    End    Down    PgDn
```

| Direction | Numpad / Number Row | Modern Key Alternative |
| :--- | :---: | :---: |
| Up (North) | `8` | `Up Arrow` |
| Down (South) | `2` | `Down Arrow` |
| Left (West) | `4` | `Left Arrow` |
| Right (East) | `6` | `Right Arrow` |
| Up-Left (NW) | `7` | `Home` |
| Up-Right (NE) | `9` | `Page Up` |
| Down-Left (SW) | `1` | `End` |
| Down-Right (SE) | `3` | `Page Down` |
| Wait 1 turn (stay still) | `5` | `5` (top row or Numpad) |

> **Notes for novices:**
> - **No `WASD` or `hjkl` movement:** Moria 1.10 does not have a Rogue-like (`hjkl`) keyset or `WASD` movement (`w` is Wear/Wield, `a` is Aim Wand, `s` is Search, `d` is Drop).
> - **Direction prompts (`Which direction?`):** When aiming a wand, opening a door, tunneling, or looking, press any of the 8 movement keys above (`1`–`4`, `6`–`9`, or the Arrow / Home / End / PgUp / PgDn keys). Pressing `5` is not a valid direction when prompted; press **`Esc`** to cancel.
> - **Attacking monsters:** Simply walk into a monster's square to attack it in melee.
> - **Picking up items:** Simply walk onto an item or pile of gold to pick it up automatically.

---

## 2. Exploration & Navigation

| Key | Action | Beginner Notes |
| :---: | :--- | :--- |
| `.` then `<Dir>` | **Run** in a direction | Walks automatically down corridors and around corners; stops at intersections, doors, stairs, or when a monster appears. |
| `>` | **Go down** stairs | Stand on `>` and press `Shift+.` (`>`) to descend 50 feet deeper (one-way descent). |
| `s` | **Search** once | Searches the 8 squares around you for hidden traps and secret doors. |
| `S` (`Shift+S`) | **Search Mode** (toggle) | Automatically searches every time you move, at the cost of moving slower. Press `S` again to turn off. |
| `R` (`Shift+R`) | **Rest** | Type a number of turns and press `Enter` to heal HP/Mana. Stops automatically if a monster wakes up nearby or you get hungry. |
| `l` (lowercase L) | **Look** in a direction | Prompts for a direction and tells you what is in your line of sight. |
| `o` | **Open** door or chest | Prompts for a direction. Opens closed doors (`+`) and unlocks/opens chests (`&`). |
| `c` | **Close** door | Prompts for a direction. Closes an open door (`'`). |
| `D` (`Shift+D`) | **Disarm** trap or chest | Prompts for a direction. Attempts to disarm a visible trap (`^`) or trapped chest (`&`). |
| `T` (`Shift+T`) | **Tunnel** / dig | Prompts for a direction. Digs through rubble (`:`), mineral veins, or granite walls (`#`). Much faster if wielding a shovel or pick. |

---

## 3. Inventory & Equipment

| Key | Action | Beginner Notes |
| :---: | :--- | :--- |
| `i` | **Inventory** list | Shows items in your backpack (`a`, `b`, `c`...). Press `e` to switch to Equipment, or `Space` to return. |
| `e` | **Equipment** list | Shows what you are currently wielding and wearing. Press `i` to switch to Inventory, or `Space` to return. |
| `w` | **Wear / Wield** item | Equip a weapon, armor, shield, ring, or amulet from your backpack. Press `*` at the prompt to view your inventory list. |
| `t` | **Take off** item | Unequip an item and move it back to your backpack. (Cursed items cannot be taken off until uncursed.) |
| `d` | **Drop** item | Drops an item from your backpack onto the floor beneath you (must be an empty floor tile). |
| `f` | **Fire / Throw** item | Throw any item, or fire arrows/bolts/pebbles when wielding a matching bow/crossbow/sling. |

---

## 4. Food, Potions, Scrolls, Wands, Staffs & Magic

| Key | Action | Beginner Notes |
| :---: | :--- | :--- |
| `E` (`Shift+E`) | **Eat** food | Eat rations, mushrooms, or food from your backpack before you starve (`Weak` / `Hungry` at bottom-left). |
| `q` | **Quaff** potion | Drink a potion (`!`). |
| `r` | **Read** scroll | Read a scroll (`?`). Does not work while blind. |
| `a` | **Aim** wand | Aim a wand (`-`) in a chosen direction. |
| `u` | **Use** staff | Activate a staff (`_`). |
| `b` | **Browse** book | View the spells/prayers in a Magic Book or Holy Book, their level, mana cost, and whether you know them (`TRUE`/`FALSE`). |
| `m` | **Cast** magic spell | For Mages, Rangers, and Rogues carrying a Magic Book. Press `*` at the prompt to list known spells. |
| `p` | **Recite** prayer | For Priests and Paladins carrying a Holy Book. Press `*` at the prompt to list known prayers. |

---

## 5. Information, Help & System Commands

| Key | Action | Beginner Notes |
| :---: | :--- | :--- |
| `?` (`Shift+/`) | **Command Help** | Displays the in-game command summary screen. |
| `/` | **Identify symbol** | Press `/` then any map character (like `k`, `D`, `&`, `^`) to see what it means. |
| `A` (`Shift+A`) | **Abbreviations** | Lists magic item abbreviations (`RF`, `RA`, `SD`, `HA`, etc.). |
| `C` (`Shift+C`) | **Character Sheet** | Ask `Print to file? (Y/N)`: press **`N`** to view your full stats on screen, or **`Y`** to write them to a text file. |
| `L` (`Shift+L`) | **Current Location** | Shows your map section and `[row,col]` coordinates. |
| `P` (`Shift+P`) | **Print Map** | Saves your explored dungeon map to a text file. |
| `v` | **Version & Credits** | Displays the original 1984 Moria 1.10 version and author credits. |
| `Ctrl+R` | **Redraw Screen** | Refreshes the dungeon display if anything looks garbled. |
| `Ctrl+M` | **Repeat Message** | Re-displays the most recent top-line message. |
| `Ctrl+Z` | **Save and Exit** | Prompts for a save filename, writes your character & current floor, and exits cleanly. |
| `Ctrl+Y` | **Quit Game** | Prompts `Quit? (Y/N)`. Pressing `Y` exits immediately without saving (no gravestone/high score). |

---

## 6. Saving & Loading Games

- **To save:** Press **`Ctrl+Z`**, type a filename (for example `hero.sav`), and press **`Enter`**.
- **To load a save:** Pass the save filename as a command-line argument when launching the game:
  ```text
  moria110.exe hero.sav
  ```
- **Permadeath:** Just like the original 1984 VMS binary, loading a save file **deletes the save file from disk** and consumes its unique 70-character key in `MASTER.DAT`. Copying a save file to reuse it will trigger `Data Corruption Error.`

---

## 7. Quick Map Symbol Reference

| Symbol | Meaning | Symbol | Meaning |
| :---: | :--- | :---: | :--- |
| `@` | You (the player) | `#` | Stone wall |
| `.` | Floor | `+` | Closed door |
| `'` | Open door | `>` | Down staircase |
| `^` | Trap | `:` / `;` | Rubble / Loose rock |
| `$` | Gold / Treasure | `&` | Chest |
| `!` | Potion | `?` | Scroll |
| `-` / `_` | Wand / Staff | `=` / `"` | Ring / Amulet |
| `,` | Food / Mushroom | `a`–`z`, `A`–`Z` | Monsters |
