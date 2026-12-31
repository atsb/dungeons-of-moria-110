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
aim (void)
{
  int j, k, item_val, dir, bit;
  boolean redr = FALSE;
  boolean ident = FALSE;
  u32 f;

  if (inven_ctr <= 0)
    {
      msg_print ("But you are not carrying anything.");
      free_turn_flag = TRUE;
      return;
    }
  if (!find_range (65, 65, &j, &k))
    {
      msg_print ("You are not carrying any wands.");
      free_turn_flag = TRUE;
      return;
    }
  if (!get_item (&item_val, "Aim which wand?", &redr, j, k))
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
  if (!get_dir ("Which direction?", &dir, NULL, NULL, NULL))
    {
      free_turn_flag = TRUE;
      return;
    }
  if (py.flags.confused > 0)
    {
      msg_print ("You are confused...");
      do
        {
          dir = randint (9);
        }
      while (dir == 5);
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
      if (bit == 22)
        {
          /* Wand of Wonder: random effect 1..21 */
          bit = randint (21);
        }
      switch (bit)
        {
        case 1: /* Light */
          light_line (dir, char_row, char_col);
          ident = TRUE;
          break;
        case 2: /* Lightning Bolts */
          fire_bolt (1, dir, char_row, char_col, damroll ("4d8"),
                     "Lightning Bolt");
          ident = TRUE;
          break;
        case 3: /* Frost Bolts */
          fire_bolt (4, dir, char_row, char_col, damroll ("6d9"),
                     "Frost Bolt");
          ident = TRUE;
          break;
        case 4: /* Fire Bolts */
          fire_bolt (5, dir, char_row, char_col, damroll ("8d10"),
                     "Fire Bolt");
          ident = TRUE;
          break;
        case 5: /* Stone-to-Mud */
          ident = wall_to_mud (dir, char_row, char_col);
          break;
        case 6: /* Polymorph */
          ident = poly_monster (dir, char_row, char_col);
          break;
        case 7: /* Heal Monster */
          ident = hp_monster (dir, char_row, char_col, -damroll ("4d6"));
          break;
        case 8: /* Haste Monster */
          ident = speed_monster (dir, char_row, char_col, 1);
          break;
        case 9: /* Slow Monster */
          ident = speed_monster (dir, char_row, char_col, -1);
          break;
        case 10: /* Confuse Monster */
          ident = confuse_monster (dir, char_row, char_col);
          break;
        case 11: /* Sleep Monster */
          ident = sleep_monster (dir, char_row, char_col);
          break;
        case 12: /* Drain Life (exact moria.obj: hp_monster(..., 40)) */
          ident = hp_monster (dir, char_row, char_col, 40);
          break;
        case 13: /* Trap/Door Destruction */
          ident = td_destroy2 (dir, char_row, char_col);
          break;
        case 14: /* Magic Missile */
          fire_bolt (0, dir, char_row, char_col, damroll ("2d5"),
                     "Magic Missle");
          ident = TRUE;
          break;
        case 15: /* Wall Building */
          ident = build_wall (dir, char_row, char_col);
          break;
        case 16: /* Clone Monster */
          ident = clone_monster (dir, char_row, char_col);
          break;
        case 17: /* Teleport Away */
          ident = teleport_monster (dir, char_row, char_col);
          break;
        case 18: /* Disarming */
          ident = disarm_all (dir, char_row, char_col);
          break;
        case 19: /* Lightning Balls */
          fire_ball (1, dir, char_row, char_col, damroll ("3d7"),
                     "Lightning Ball");
          ident = TRUE;
          break;
        case 20: /* Cold Balls */
          fire_ball (4, dir, char_row, char_col, damroll ("5d8"), "Cold Ball");
          ident = TRUE;
          break;
        case 21: /* Fire Balls */
          fire_ball (5, dir, char_row, char_col, damroll ("8d10"),
                     "Fire Ball");
          ident = TRUE;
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
