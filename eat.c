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
eat (void)
{
  int j, k, item_val, bit;
  boolean redr = FALSE;
  boolean ident = FALSE;
  u32 f;

  if (inven_ctr <= 0)
    {
      msg_print ("But you are not carrying anything.");
      free_turn_flag = TRUE;
      return;
    }
  if (!find_range (80, 80, &j, &k))
    {
      msg_print ("You are not carrying any food.");
      free_turn_flag = TRUE;
      return;
    }
  if (!get_item (&item_val, "Eat what?", &redr, j, k))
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

  f = inventory[item_val].flags;
  while (f != 0UL)
    {
      int lv = inventory[item_val].level;
      bit = bit_pos (&f);
      switch (bit)
        {
        case 1: /* Poison */
          py.flags.poisoned += randint (10) + lv;
          prt_poisoned ();
          ident = TRUE;
          break;
        case 2: /* Blindness */
          py.flags.blind += randint (50) + lv * 10;
          prt_blind ();
          msg_print ("A veil of darkness surrounds you.");
          move_light (char_row, char_col, char_row, char_col);
          ident = TRUE;
          break;
        case 3: /* Paranoia */
          py.flags.afraid += randint (10) + lv;
          prt_afraid ();
          msg_print ("You feel terrified!");
          ident = TRUE;
          break;
        case 4: /* Confusion */
          py.flags.confused += randint (10) + lv;
          prt_confused ();
          msg_print ("You feel drugged.");
          break;
        case 5: /* Hallucination */
          py.flags.image += randint (200) + lv * 25 + 200;
          break;
        case 6: /* Cure Poison */
          if (cure_poison ())
            {
              ident = TRUE;
            }
          break;
        case 7: /* Cure Blindness */
          if (cure_blindness ())
            {
              ident = TRUE;
            }
          break;
        case 8: /* Cure Paranoia */
          if (py.flags.afraid > 1)
            {
              py.flags.afraid = 1;
              ident = TRUE;
            }
          break;
        case 9: /* Cure Confusion */
          if (cure_confusion ())
            {
              ident = TRUE;
            }
          break;
        case 10: /* Weakness (lose STR) */
          if (!py.flags.sustain_str)
            ident = TRUE;
          lose_str ();
          break;
        case 11: /* Unhealth (lose CON) */
          if (!py.flags.sustain_con)
            ident = TRUE;
          lose_con ();
          break;
        case 12: /* Lose INT */
          if (!py.flags.sustain_int)
            ident = TRUE;
          lose_int ();
          break;
        case 13: /* Lose WIS */
          if (!py.flags.sustain_wis)
            ident = TRUE;
          lose_wis ();
          break;
        case 14: /* Lose DEX */
          if (!py.flags.sustain_dex)
            ident = TRUE;
          lose_dex ();
          break;
        case 15: /* Lose CHR */
          if (!py.flags.sustain_chr)
            ident = TRUE;
          lose_chr ();
          break;
        case 16: /* Restore STR */
          if (res_stat (0))
            {
              msg_print ("You feel your strength returning.");
              ident = TRUE;
            }
          break;
        case 17: /* Restore CON */
          if (res_stat (4))
            {
              msg_print ("You feel your health returning.");
              ident = TRUE;
            }
          break;
        case 18: /* Restore INT */
          if (res_stat (1))
            {
              msg_print ("Your head spins a moment.");
              ident = TRUE;
            }
          break;
        case 19: /* Restore WIS */
          if (res_stat (2))
            {
              msg_print ("You feel your wisdom returning.");
              ident = TRUE;
            }
          break;
        case 20: /* Restore DEX */
          if (res_stat (3))
            {
              msg_print ("You more dexteritous.");
              ident = TRUE;
            }
          break;
        case 21: /* Restore CHR */
          if (res_stat (5))
            {
              msg_print ("Your skins starts itching.");
              ident = TRUE;
            }
          break;
        case 22: /* Minor Cure */
          if (hp_player (randint (3), "poisoness food."))
            {
              ident = TRUE;
            }
          break;
        case 23: /* Light Cure */
          if (hp_player (randint (6), "poisoness food."))
            {
              ident = TRUE;
            }
          break;
        case 24: /* Moderate Cure */
          if (hp_player (randint (12), "poisoness food."))
            {
              ident = TRUE;
            }
          break;
        case 25: /* Cure Wounds */
          if (hp_player (damroll ("3d6"), "poisoness food."))
            {
              ident = TRUE;
            }
          break;
        case 26: /* Cure Serious Wounds */
          if (hp_player (damroll ("3d12"), "poisoness food."))
            {
              ident = TRUE;
            }
          break;
        case 27: /* Poison damage 1d4 */
          if (hp_player (-randint (4), "poisoness food."))
            {
              ident = TRUE;
            }
          break;
        case 28: /* Poison damage 1d8 */
          if (hp_player (-randint (8), "poisoness food."))
            {
              ident = TRUE;
            }
          break;
        case 29: /* Poison damage 2d8 */
          if (hp_player (-damroll ("2d8"), "poisoness food."))
            {
              ident = TRUE;
            }
          break;
        case 30: /* Poison damage 3d8 */
          if (hp_player (-damroll ("3d8"), "poisoness food."))
            {
              ident = TRUE;
            }
          break;
        case 31: /* Drain max HP */
          py.misc.mhp -= 1;
          if (py.misc.chp > (float)py.misc.mhp)
            {
              py.misc.chp = (float)py.misc.mhp;
            }
          take_hit (1, "poisoness food.");
          prt_hp ();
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

  add_food (inventory[item_val].p1);
  prt_hunger ();
  inven_destroy (item_val);
}
