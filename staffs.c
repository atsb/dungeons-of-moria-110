/*
 * The Dungeons of Moria - Version 1.10 (ANSI C89 Port)
 * Original VMS Pascal version COPYRIGHT (c) 1983-1985 Robert Alan Koeneke 
 * and Jimmey Wayne Todd
 * C89 Port Copyright (C) 2023-2026 Adam Bilbrough
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#include <stdio.h>
#include "types.h"
#include "externs.h"

void
use (void)
{
  int j, k, item_val, bit, i;
  boolean redr = FALSE;
  boolean ident = FALSE;
  u32 f;

  if (inven_ctr <= 0)
    {
      msg_print ("But you are not carrying anything.");
      free_turn_flag = TRUE;
      return;
    }
  if (!find_range (55, 55, &j, &k))
    {
      msg_print ("You are not carrying any staffs.");
      free_turn_flag = TRUE;
      return;
    }
  if (!get_item (&item_val, "Use which staff?", &redr, j, k))
    {
      if (redr)
        {
          draw_cave ();
        }
      free_turn_flag = TRUE;
      return;
    }
  if (redr)
    {
      draw_cave ();
    }
  if (inventory[item_val].p1 <= 0)
    {
      return;
    }
  inventory[item_val].p1--;

  f = inventory[item_val].flags;
  while (f != 0UL)
    {
      bit = bit_pos (&f);
      switch (bit)
        {
        case 1: /* Light */
          ident = light_area (char_row, char_col);
          break;
        case 2: /* Secret Door Location */
          ident = detect_sdoor ();
          break;
        case 3: /* Trap Location */
          ident = detect_trap ();
          break;
        case 4: /* Treasure Location */
          ident = detect_treasure ();
          break;
        case 5: /* Object Location */
          ident = detect_object ();
          break;
        case 6: /* Teleportation */
          teleport (100);
          ident = TRUE;
          break;
        case 7: /* Earthquakes */
          ident = earthquake ();
          break;
        case 8: /* Summoning */
          for (i = 0; i < randint (4); i++)
            {
              summon_monster (char_row, char_col, FALSE);
            }
          ident = TRUE;
          break;
        case 9: /* Genocide */
          ident = genocide ();
          break;
        case 10: /* Trap Creation */
          trap_creation ();
          break;
        case 11: /* Door Creation */
          ident = door_creation ();
          break;
        case 12: /* Haste Monsters */
          ident = speed_monsters (1);
          break;
        case 13: /* Slow Monsters */
          ident = speed_monsters (-1);
          break;
        case 14: /* Sleep Monsters */
          ident = sleep_monsters2 ();
          break;
        case 15: /* Cure Light Wounds */
          ident = hp_player (randint (8), "a staff.");
          break;
        case 16: /* Detect Invisible */
          ident = detect_invisible ();
          break;
        case 17: /* Speed */
          if (py.flags.fast == 0)
            {
              change_speed (-1);
              msg_print ("You feel yourself moving faster.");
            }
          py.flags.fast += randint (30) + 15;
          ident = TRUE;
          break;
        case 18: /* Slowness */
          if (py.flags.slow == 0)
            {
              change_speed (1);
              msg_print ("You feel yourself moving slower.");
            }
          py.flags.slow += randint (30) + 15;
          ident = TRUE;
          break;
        case 19: /* Mass Polymorph */
          ident = mass_poly ();
          break;
        case 20: /* Remove Curse */
          remove_curse ();
          ident = TRUE;
          break;
        case 21: /* Detect Evil */
          ident = detect_evil ();
          break;
        case 22: /* Curing */
          if (cure_blindness ())
            {
              ident = TRUE;
            }
          if (cure_poison ())
            {
              ident = TRUE;
            }
          if (cure_confusion ())
            {
              ident = TRUE;
            }
          break;
        case 23: /* Dispell Evil */
          ident = dispel_creature (0x00008000UL, 60);
          break;
        case 24: /* Mass Genocide */
          ident = mass_genocide ();
          break;
        case 25: /* Darkness */
          ident = unlight_area (char_row, char_col);
          break;
        default:
          break;
        }
    }
  if (ident)
    {
      identify (inventory[item_val].tval, inventory[item_val].subval);
    }
  gain_ident_exp (&inventory[item_val]);
}
