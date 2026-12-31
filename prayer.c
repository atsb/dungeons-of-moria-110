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
pray (void)
{
  spl_type spell;
  int j, k, book_val, num, sn, sc, dir, i;
  boolean redr = FALSE;

  if (py.flags.blind > 0)
    {
      msg_print ("You can't see to read your prayer!");
      free_turn_flag = TRUE;
      return;
    }
  if (py.flags.confused > 0)
    {
      msg_print ("You are too confused...");
      free_turn_flag = TRUE;
      return;
    }
  if (!class_list[py.misc.pclass].pspell)
    {
      msg_print ("Pray hard enough and your prayers may be answered.");
      free_turn_flag = TRUE;
      return;
    }
  if (inven_ctr <= 0)
    {
      msg_print ("But you are not carrying any Holy Books!");
      free_turn_flag = TRUE;
      return;
    }
  if (!find_range (91, 91, &j, &k))
    {
      msg_print ("But you are not carrying any Holy Books!");
      free_turn_flag = TRUE;
      return;
    }
  if (!get_item (&book_val, "Use which Holy Book?", &redr, j, k))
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
  if (!get_spell (spell, num, &sn, &sc, "Recite which prayer?", &redr))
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
      msg_print ("You lost your concentration!");
    }
  else
    {
      switch (sn)
        {
        case 1: /* Detect Evil */
          detect_evil ();
          break;
        case 2: /* Cure Minor Wounds */
          hp_player (damroll ("2d4"), "a prayer.");
          break;
        case 3: /* Detect Treasure */
          detect_treasure ();
          break;
        case 4: /* Detect Objects */
          detect_object ();
          break;
        case 5: /* Remove Confusion */
          cure_confusion ();
          break;
        case 6: /* Cure Light Wounds */
          hp_player (damroll ("4d4"), "a prayer.");
          break;
        case 7: /* Call Light */
          light_area (char_row, char_col);
          break;
        case 8: /* Find Traps */
          detect_trap ();
          break;
        case 9: /* Remove Fear */
          if (py.flags.afraid > 0)
            {
              py.flags.afraid = 0;
              prt_afraid ();
              msg_print ("You feel bolder now.");
            }
          break;
        case 10: /* Blind Creature */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              confuse_monster (dir, char_row, char_col);
            }
          break;
        case 11: /* Portal */
          teleport (py.misc.lev * 3);
          break;
        case 12: /* Cure Medium Wounds */
          hp_player (damroll ("8d4"), "a prayer.");
          break;
        case 13: /* Calm Monster */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              sleep_monster (dir, char_row, char_col);
            }
          break;
        case 14: /* Create Food */
          create_food ();
          break;
        case 15: /* Remove Curse */
          for (i = 1; i <= EQUIP_AUX; i++)
            {
              inventory[i].flags &= ~0x40000000UL;
            }
          break;
        case 16: /* Perceive Power (exact moria.obj: probe_monster) */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              probe_monster (dir, char_row, char_col);
            }
          break;
        case 17: /* Detect Secret Doors */
          detect_sdoor ();
          break;
        case 18: /* Neutralize Poison */
          cure_poison ();
          break;
        case 19: /* Orb of Draining */
          if (get_dir ("Which direction?", &dir, NULL, NULL, NULL))
            {
              fire_ball (0, dir, char_row, char_col,
                         damroll ("3d6") + py.misc.lev, "Black Sphere");
            }
          break;
        case 20: /* Cure Serious Wounds */
          hp_player (damroll ("12d4"), "a prayer.");
          break;
        case 21: /* Protection from Evil */
          protect_evil ();
          break;
        case 22: /* Cure Blindness */
          cure_blindness ();
          break;
        case 23: /* Identify */
          ident_spell ();
          break;
        case 24: /* Sense Surroundings */
          map_area ();
          break;
        case 25: /* Cure Critical Wounds */
          hp_player (damroll ("16d4"), "a prayer.");
          break;
        case 26: /* Turn Undead */
          turn_undead ();
          break;
        case 27: /* Dispell Undead */
          dispel_creature (0x00010000UL, py.misc.lev * 3);
          break;
        case 28: /* Heal */
          hp_player (200, "a prayer.");
          break;
        case 29: /* Dispell Evil */
          dispel_creature (0x00008000UL, py.misc.lev * 3);
          break;
        case 30: /* Glyph of Warding */
          warding_glyph ();
          break;
        case 31: /* Holy Prayer */
          dispel_creature (0x00008000UL, py.misc.lev * 4);
          cure_confusion ();
          if (py.flags.afraid > 0)
            {
              py.flags.afraid = 0;
              prt_afraid ();
            }
          cure_poison ();
          cure_blindness ();
          hp_player (1000, "a prayer.");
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
          msg_print ("You faint from fatigue!");
          py.flags.paralysis += randint (5 * (over > 0 ? over : 1));
          py.misc.cmana = 0.0f;
        }
      else
        {
          py.misc.cmana -= (float)magic_spell[py.misc.pclass][sn].smana;
        }
      prt_mana ();
    }
}
