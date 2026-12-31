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
cast (void)
{
  spl_type spell;
  int j, k, book_val, num, sn, sc, dir, i;
  boolean redr = FALSE;

  if (py.flags.blind > 0)
    {
      msg_print ("You can't see to read your spell book!");
      free_turn_flag = TRUE;
      return;
    }
  if (py.flags.confused > 0)
    {
      msg_print ("You are too confused...");
      free_turn_flag = TRUE;
      return;
    }
  if (!class_list[py.misc.pclass].mspell)
    {
      msg_print ("You can't cast spells!");
      free_turn_flag = TRUE;
      return;
    }
  if (inven_ctr <= 0)
    {
      msg_print ("But you are not carrying any spell-books!");
      free_turn_flag = TRUE;
      return;
    }
  if (!find_range (90, 90, &j, &k))
    {
      msg_print ("But you are not carrying any spell-books!");
      free_turn_flag = TRUE;
      return;
    }
  if (!get_item (&book_val, "Use which spell-book?", &redr, j, k))
    {
      if (redr)
        {
          draw_cave ();
        }
      free_turn_flag = TRUE;
      return;
    }
  {
    u32 bf = inventory[book_val].flags;
    num = 0;
    while (bf != 0UL)
      {
        int bit = bit_pos (&bf);
        if (bit >= 1 && bit <= MAX_SPELLS
            && magic_spell[py.misc.pclass][bit].learned
            && magic_spell[py.misc.pclass][bit].slevel <= py.misc.lev)
          {
            int fail = magic_spell[py.misc.pclass][bit].sfail
                       + 3
                             * (magic_spell[py.misc.pclass][bit].slevel
                                - py.misc.lev);
            if ((float)magic_spell[py.misc.pclass][bit].smana > py.misc.cmana)
              {
                fail += (int)((float)magic_spell[py.misc.pclass][bit].smana
                              - py.misc.cmana)
                        * 10;
              }
            if (fail < 1)
              fail = 1;
            if (fail > 95)
              fail = 95;
            num++;
            spell[num].splnum = bit;
            spell[num].splchn = fail;
          }
      }
  }
  if (!get_spell (spell, num, &sn, &sc, "Cast which spell?", &redr))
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

  if (randint (100) < sc)
    {
      msg_print ("You failed to get the spell off!");
    }
  else
    {
      switch (sn)
        {
        case 1: /* Magic Missle */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              fire_bolt (0, dir, char_row, char_col, damroll ("2d5"),
                         "Magic Missle");
            }
          break;
        case 2: /* Detect Monsters */
          detect_monsters ();
          break;
        case 3: /* Phase Door */
          teleport (10);
          break;
        case 4: /* Light Area */
          light_area (char_row, char_col);
          break;
        case 5: /* Cure Light Wounds */
          hp_player (damroll ("4d4"), "a magic spell.");
          break;
        case 6: /* Find Hidden Traps/Doors */
          detect_sdoor ();
          detect_trap ();
          break;
        case 7: /* Teleport Self */
          teleport (py.misc.lev * 5);
          break;
        case 8: /* Confusion I */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              confuse_monster (dir, char_row, char_col);
            }
          break;
        case 9: /* Lightning Bolt */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              fire_bolt (1, dir, char_row, char_col,
                         damroll ("3d7") + py.misc.lev, "Lightning Bolt");
            }
          break;
        case 10: /* Identify */
          ident_spell ();
          break;
        case 11: /* Trap/Door Destruction */
          td_destroy ();
          break;
        case 12: /* Sleep I */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              sleep_monster (dir, char_row, char_col);
            }
          break;
        case 13: /* Cure Poison */
          cure_poison ();
          break;
        case 14: /* Remove Curse */
          for (i = EQUIP_WIELD; i <= EQUIP_AUX; i++)
            {
              inventory[i].flags &= ~0x40000000UL;
            }
          break;
        case 15: /* Frost Bolt */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              fire_bolt (4, dir, char_row, char_col,
                         damroll ("5d8") + py.misc.lev, "Frost Bolt");
            }
          break;
        case 16: /* Turn Stone to Mud */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              wall_to_mud (dir, char_row, char_col);
            }
          break;
        case 17: /* Recharge Item I */
          recharge (randint (2));
          break;
        case 18: /* Sleep II */
          sleep_monsters1 (char_row, char_col);
          break;
        case 19: /* Polymorph Other */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              poly_monster (dir, char_row, char_col);
            }
          break;
        case 20: /* Detect Invisible */
          detect_invisible ();
          break;
        case 21: /* Sleep III */
          sleep_monsters2 ();
          break;
        case 22: /* Fire Bolt */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              fire_bolt (5, dir, char_row, char_col,
                         damroll ("8d10") + py.misc.lev, "Fire Bolt");
            }
          break;
        case 23: /* Slow Monster */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              speed_monster (dir, char_row, char_col, -1);
            }
          break;
        case 24: /* Frost Ball (exact moria.obj 0x2ddcc quirk: fire vuln bit) */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              fire_ball (5, dir, char_row, char_col,
                         damroll ("5d8") + py.misc.lev, "Frost Ball");
            }
          break;
        case 25: /* Recharge Item II */
          recharge (damroll ("2d2"));
          break;
        case 26: /* Teleport Other */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              teleport_monster (dir, char_row, char_col);
            }
          break;
        case 27: /* Haste Self */
          if (py.flags.fast == 0)
            {
              change_speed (-1);
              msg_print ("You feel yourself moving faster.");
            }
          py.flags.fast += randint (20) + py.misc.lev;
          break;
        case 28: /* Fire Ball */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              fire_ball (5, dir, char_row, char_col,
                         damroll ("8d10") + py.misc.lev, "Fire Ball");
            }
          break;
        case 29: /* Minor Creation (exact moria.obj 2dfa2: typ=1 object only) */
          summon_object (char_row, char_col, 1, 1);
          break;
        case 30: /* Genocide */
          genocide ();
          break;
        case 31: /* Mass Genocide */
          mass_genocide ();
          break;
        default:
          break;
        }
      if (!free_turn_flag)
        {
          if (magic_spell[py.misc.pclass][sn].sexp > 0)
            {
              int xp = (int)((float)magic_spell[py.misc.pclass][sn].sexp
                             / (float)(py.misc.lev > 0 ? py.misc.lev : 1)
                             + 0.5f);
              py.misc.exp += xp;
              gain_level ();
            }
        }
    }

  if (!free_turn_flag)
    {
      if ((float)magic_spell[py.misc.pclass][sn].smana > py.misc.cmana)
        {
          int over = (int)((float)magic_spell[py.misc.pclass][sn].smana
                           - py.misc.cmana);
          msg_print ("You faint from the effort!");
          py.flags.paralysis += randint (5 * (over > 0 ? over : 1));
          py.misc.cmana = 0.0f;
          if (randint (3) == 1)
            {
              msg_print ("You have damaged your health!");
              py.stat.ccon = adjust_stat (py.stat.ccon, -1);
              prt_stat ("CON : ", py.stat.ccon, 10);
            }
        }
      else
        {
          py.misc.cmana -= (float)magic_spell[py.misc.pclass][sn].smana;
        }
      prt_mana ();
    }
}
