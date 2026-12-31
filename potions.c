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
quaff (void)
{
  int j, k, item_val, bit, tv;
  boolean redr = FALSE;
  boolean ident = FALSE;
  u32 f;

  if (inven_ctr <= 0)
    {
      msg_print ("But you are not carrying anything.");
      free_turn_flag = TRUE;
      return;
    }
  if (!find_range (75, 76, &j, &k))
    {
      msg_print ("You are not carrying any potions.");
      free_turn_flag = TRUE;
      return;
    }
  if (!get_item (&item_val, "Quaff which potion?", &redr, j, k))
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

  tv = inventory[item_val].tval;
  f = inventory[item_val].flags;

  if (tv == 75)
    {
      while (f != 0UL)
        {
          bit = bit_pos (&f);
          switch (bit)
            {
            case 1: /* Gain Strength */
              if (inc_stat (0))
                {
                  msg_print ("Wow!  What bulging muscles!");
                  ident = TRUE;
                }
              break;
            case 2: /* Poison (Lose Strength) */
              if (!py.flags.sustain_str)
                ident = TRUE;
              lose_str ();
              break;
            case 3: /* Restore Strength */
              res_stat (0);
              msg_print ("You feel warm all over.");
              ident = TRUE;
              break;
            case 4: /* Gain Intelligence */
              if (inc_stat (1))
                {
                  msg_print ("Aren't you brilliant!");
                  ident = TRUE;
                }
              break;
            case 5: /* Lose Intelligence */
              msg_print ("This potion tastes very dull.");
              if (!py.flags.sustain_int)
                ident = TRUE;
              lose_int ();
              break;
            case 6: /* Restore Intelligence */
              res_stat (1);
              msg_print ("You have have a warm feeling.");
              ident = TRUE;
              break;
            case 7: /* Gain Wisdom */
              if (inc_stat (2))
                {
                  msg_print ("You suddenly have a profound thought!");
                  ident = TRUE;
                }
              break;
            case 8: /* Lose Wisdom */
              if (!py.flags.sustain_wis)
                ident = TRUE;
              lose_wis ();
              break;
            case 9: /* Restore Wisdom */
              if (res_stat (2))
                {
                  msg_print ("You feel your wisdom returning.");
                  ident = TRUE;
                }
              break;
            case 10: /* Gain Charisma */
              if (inc_stat (5))
                {
                  msg_print ("Gee, ain't you cute!");
                  ident = TRUE;
                }
              break;
            case 11: /* Ugliness (Lose Charisma) */
              if (!py.flags.sustain_chr)
                ident = TRUE;
              lose_chr ();
              break;
            case 12: /* Restore Charisma */
              if (res_stat (5))
                {
                  msg_print ("You feel your looks returning.");
                  ident = TRUE;
                }
              break;
            case 13: /* Cure Light Wounds */
              if (hp_player (damroll ("2d7"), "a potion."))
                {
                  ident = TRUE;
                }
              break;
            case 14: /* Cure Serious Wounds */
              if (hp_player (damroll ("4d7"), "a potion."))
                {
                  ident = TRUE;
                }
              break;
            case 15: /* Cure Critical Wounds */
              if (hp_player (damroll ("6d7"), "a potion."))
                {
                  ident = TRUE;
                }
              break;
            case 16: /* Healing */
              if (hp_player (1000, "a potion."))
                {
                  ident = TRUE;
                }
              break;
            case 17: /* Gain Constitution (exact moria.obj quirk: chp += mhp) */
              if (inc_stat (4))
                {
                  py.misc.mhp += 1;
                  py.misc.chp += (float)py.misc.mhp;
                  prt_hp ();
                  msg_print ("You feel tingly for a moment.");
                  ident = TRUE;
                }
              break;
            case 18: /* Gain Experience */
              {
                int gain = (py.misc.exp / 2) + 10;
                py.misc.exp += gain;
                msg_print ("You feel more experienced.");
                gain_level ();
                ident = TRUE;
              }
              break;
            case 19: /* Sleep (exact moria.obj: no free_act check) */
              msg_print ("You fall asleep.");
              py.flags.paralysis += randint (4) + 4;
              ident = TRUE;
              break;
            case 20: /* Blindness */
              msg_print ("You are covered by a veil of darkness.");
              py.flags.blind += randint (100) + 100;
              prt_blind ();
              move_light (char_row, char_col, char_row, char_col);
              ident = TRUE;
              break;
            case 21: /* Confusion */
              msg_print ("Hey!  This is good stuff!  * Hick! *");
              py.flags.confused += randint (20) + 12;
              prt_confused ();
              ident = TRUE;
              break;
            case 22: /* Poison */
              msg_print ("You feel very sick.");
              py.flags.poisoned += randint (15) + 10;
              prt_poisoned ();
              ident = TRUE;
              break;
            case 23: /* Haste Self */
              if (py.flags.fast == 0)
                {
                  change_speed (-1);
                  msg_print ("You feel yourself moving faster.");
                }
              py.flags.fast += randint (25) + 15;
              ident = TRUE;
              break;
            case 24: /* Slowness */
              if (py.flags.slow == 0)
                {
                  change_speed (1);
                  msg_print ("You feel yourself moving slower.");
                }
              py.flags.slow += randint (25) + 15;
              ident = TRUE;
              break;
            case 25: /* Detect Monsters */
              if (detect_monsters ())
                {
                  ident = TRUE;
                }
              break;
            case 26: /* Gain Dexterity */
              if (inc_stat (3))
                {
                  msg_print ("You feel more limber!");
                  ident = TRUE;
                }
              break;
            case 27: /* Restore Dexterity */
              if (res_stat (3))
                {
                  msg_print ("You feel less clumsy.");
                  ident = TRUE;
                }
              break;
            case 28: /* Restore Constitution */
              if (res_stat (4))
                {
                  msg_print ("You feel your health returning!");
                  ident = TRUE;
                }
              break;
            case 29: /* Cure Blindness (combo) */
              cure_blindness ();
              break;
            case 30: /* Cure Confusion (combo) */
              cure_confusion ();
              break;
            case 31: /* Cure Poison (combo) */
              cure_poison ();
              break;
            default:
              break;
            }
        }
    }
  else if (tv == 76)
    {
      while (f != 0UL)
        {
          bit = bit_pos (&f);
          switch (bit)
            {
            case 1: /* Learning */
              if (class_list[py.misc.pclass].mspell)
                {
                  boolean r = FALSE;
                  learn_spell (&r);
                  if (r)
                    {
                      draw_cave ();
                    }
                  ident = TRUE;
                }
              else if (class_list[py.misc.pclass].pspell)
                {
                  learn_prayer ();
                  ident = TRUE;
                }
              break;
            case 2: /* Lose Memories (exact moria.obj: randint(exp/5)+exp/5) */
              {
                int fifth = py.misc.exp / 5;
                msg_print ("You feel your memories fade...");
                if (fifth > 0)
                  {
                    lose_exp (randint (fifth) + fifth);
                  }
                ident = TRUE;
              }
              break;
            case 3: /* Salt Water */
              py.flags.poisoned = 0;
              prt_poisoned ();
              if (py.flags.food > 150)
                {
                  py.flags.food = 150;
                }
              py.flags.paralysis = 4;
              msg_print ("The potion makes you vomit!");
              ident = TRUE;
              break;
            case 4: /* Invulnerability */
              if (py.flags.invuln == 0)
                {
                  msg_print ("Your skin turns into steel!");
                }
              py.flags.invuln += randint (10) + 10;
              calc_bonuses ();
              prt_ac ();
              ident = TRUE;
              break;
            case 5: /* Heroism (exact moria.obj: +10 mhp/chp, +12 bth/bthb) */
              if (py.flags.hero == 0)
                {
                  py.misc.mhp += 10;
                  py.misc.chp += 10.0f;
                  py.misc.bth += 12;
                  py.misc.bthb += 12;
                  msg_print ("You feel like a HERO!");
                  prt_hp ();
                }
              py.flags.hero += randint (25) + 25;
              ident = TRUE;
              break;
            case 6: /* Super Heroism (exact moria.obj: +20 mhp/chp, +24
                       bth/bthb) */
              if (py.flags.shero == 0)
                {
                  py.misc.mhp += 20;
                  py.misc.chp += 20.0f;
                  py.misc.bth += 24;
                  py.misc.bthb += 24;
                  msg_print ("You feel like a SUPER HERO!");
                  prt_hp ();
                }
              py.flags.shero += randint (25) + 25;
              ident = TRUE;
              break;
            case 7: /* Boldness */
              if (py.flags.afraid > 0)
                {
                  py.flags.afraid = 0;
                  prt_afraid ();
                  msg_print ("You feel bolder now.");
                  ident = TRUE;
                }
              break;
            default:
              break;
            }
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
