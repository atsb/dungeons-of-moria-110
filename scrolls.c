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
read_scroll (void)
{
  int j, k, item_val, bit, tv, slot, i;
  boolean redr = FALSE;
  boolean ident = FALSE;
  boolean used_up = TRUE;
  u32 f;

  if (py.flags.blind > 0)
    {
      msg_print ("You can't see to read the scroll.");
      free_turn_flag = TRUE;
      return;
    }
  if (py.flags.confused > 0)
    {
      msg_print ("The text seems to swim about the page!");
      msg_print ("You are too confused to read...");
      free_turn_flag = TRUE;
      return;
    }
  if (inven_ctr <= 0)
    {
      msg_print ("But you are not carrying anything.");
      free_turn_flag = TRUE;
      return;
    }
  if (!find_range (70, 71, &j, &k))
    {
      msg_print ("You are not carrying any scrolls.");
      free_turn_flag = TRUE;
      return;
    }
  if (!get_item (&item_val, "Read which scroll?", &redr, j, k))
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

  if (tv == 70)
    {
      boolean first = TRUE;
      while (f != 0UL)
        {
          bit = bit_pos (&f);
          if (first)
            {
              if (bit != 4 && bit != 19 && bit != 25 && bit != 26 && bit != 31)
                {
                  msg_print ("As you read the scroll it vanishes.");
                }
              first = FALSE;
            }
          switch (bit)
            {
            case 1: /* Enchant Weapon To-Hit (exact moria.obj: always +1) */
              if (inventory[EQUIP_WIELD].tval > 0)
                {
                  vtype desc, emsg;
                  objdes_item (desc, &inventory[EQUIP_WIELD], FALSE);
                  sprintf (emsg, "Your %s glows faintly, then fades.", desc);
                  msg_print (emsg);
                  inventory[EQUIP_WIELD].tohit++;
                  inventory[EQUIP_WIELD].flags &= ~0x40000000UL;
                  calc_bonuses ();
                }
              ident = TRUE;
              break;
            case 2: /* Enchant Weapon To-Dam (exact moria.obj: always +1) */
              if (inventory[EQUIP_WIELD].tval > 0)
                {
                  vtype desc, emsg;
                  objdes_item (desc, &inventory[EQUIP_WIELD], FALSE);
                  sprintf (emsg, "Your %s glows faintly, then fades.", desc);
                  msg_print (emsg);
                  inventory[EQUIP_WIELD].todam++;
                  inventory[EQUIP_WIELD].flags &= ~0x40000000UL;
                  calc_bonuses ();
                }
              ident = TRUE;
              break;
            case 3: /* Enchant Armor (exact moria.obj: cursed first, always +1)
                     */
              slot = 0;
              if ((inventory[EQUIP_BODY].flags & 0x40000000UL) != 0UL)
                slot = EQUIP_BODY;
              else if ((inventory[EQUIP_ARM].flags & 0x40000000UL) != 0UL)
                slot = EQUIP_ARM;
              else if ((inventory[EQUIP_OUTER].flags & 0x40000000UL) != 0UL)
                slot = EQUIP_OUTER;
              else if ((inventory[EQUIP_HANDS].flags & 0x40000000UL) != 0UL)
                slot = EQUIP_HANDS;
              else if ((inventory[EQUIP_HEAD].flags & 0x40000000UL) != 0UL)
                slot = EQUIP_HEAD;
              else if (inventory[EQUIP_BODY].tval > 0)
                slot = EQUIP_BODY;
              else if (inventory[EQUIP_ARM].tval > 0)
                slot = EQUIP_ARM;
              else if (inventory[EQUIP_OUTER].tval > 0)
                slot = EQUIP_OUTER;
              else if (inventory[EQUIP_HANDS].tval > 0)
                slot = EQUIP_HANDS;
              else if (inventory[EQUIP_HEAD].tval > 0)
                slot = EQUIP_HEAD;
              if (slot > 0)
                {
                  vtype desc, emsg;
                  objdes_item (desc, &inventory[slot], FALSE);
                  sprintf (emsg, "Your %s glows faintly, then fades.", desc);
                  msg_print (emsg);
                  inventory[slot].toac++;
                  inventory[slot].flags &= ~0x40000000UL;
                  calc_bonuses ();
                  prt_ac ();
                }
              ident = TRUE;
              break;
            case 4: /* Identify */
              msg_print ("This is an identify scroll");
              ident = TRUE;
              ident_spell ();
              break;
            case 5: /* Remove Curse (exact moria.obj: always ident & msg) */
              remove_curse ();
              ident = TRUE;
              break;
            case 6: /* Light */
              ident = light_area (char_row, char_col);
              break;
            case 7: /* Summon Monster */
              for (i = 0; i < randint (3); i++)
                {
                  summon_monster (char_row, char_col, FALSE);
                }
              ident = TRUE;
              break;
            case 8: /* Phase Door */
              teleport (10);
              ident = TRUE;
              break;
            case 9: /* Teleport */
              teleport (100);
              ident = TRUE;
              break;
            case 10: /* Teleport Level */
              dun_level += (randint (2) == 1) ? 1 : -1;
              if (dun_level < 1)
                {
                  dun_level = 1;
                }
              moria_flag = TRUE;
              ident = TRUE;
              break;
            case 11: /* Monster Confusion */
              if (!py.flags.confuse_monster)
                {
                  msg_print ("Your hands begin to glow.");
                  py.flags.confuse_monster = TRUE;
                  ident = TRUE;
                }
              break;
            case 12: /* Magic Mapping */
              ident = map_area ();
              break;
            case 13: /* Sleep Monster */
              ident = sleep_monsters1 (char_row, char_col);
              break;
            case 14: /* Strange Rune (Glyph of Warding) */
              ident = warding_glyph ();
              break;
            case 15: /* Treasure Detection */
              ident = detect_treasure ();
              break;
            case 16: /* Object Detection */
              ident = detect_object ();
              break;
            case 17: /* Trap Detection */
              ident = detect_trap ();
              break;
            case 18: /* Secret Door Location */
              ident = detect_sdoor ();
              break;
            case 19: /* Mass Genocide */
              msg_print ("This is a mass genocide scroll.");
              ident = mass_genocide ();
              break;
            case 20: /* Detect Invisible */
              ident = detect_invisible ();
              break;
            case 21: /* Aggravate Monster */
              msg_print ("There is a high pitched humming noise");
              ident = aggravate_monster (20);
              break;
            case 22: /* Trap Creation */
              ident = trap_creation ();
              break;
            case 23: /* Trap/Door Destruction */
              ident = td_destroy ();
              break;
            case 24: /* Door Creation */
              ident = door_creation ();
              break;
            case 25: /* Recharging (exact moria.obj: recharge(randint(4))) */
              msg_print ("This is a Recharge-Item scroll.");
              ident = recharge (randint (4));
              break;
            case 26: /* Genocide */
              msg_print ("This is a genocide scroll.");
              ident = genocide ();
              break;
            case 27: /* Darkness */
              ident = unlight_area (char_row, char_col);
              break;
            case 28: /* Protection from Evil */
              ident = protect_evil ();
              break;
            case 29: /* Create Food */
              ident = create_food ();
              break;
            case 30: /* Dispell Undead */
              ident = dispel_creature (0x00010000UL, 60);
              break;
            case 31: /* Blank scroll */
              msg_print ("That scroll appeared to be blank.");
              ident = TRUE;
              break;
            default:
              break;
            }
        }
    }
  else if (tv == 71)
    {
      boolean first = TRUE;
      while (f != 0UL)
        {
          bit = bit_pos (&f);
          if (first)
            {
              msg_print ("As you read the scroll it vanishes.");
              first = FALSE;
            }
          switch (bit)
            {
            case 1: /* *Enchant Weapon* (exact moria.obj:
                       +randint(2)/+randint(2)) */
              if (inventory[EQUIP_WIELD].tval > 0)
                {
                  vtype desc, emsg;
                  objdes_item (desc, &inventory[EQUIP_WIELD], FALSE);
                  sprintf (emsg, "Your %s glows brightly, then fades.", desc);
                  msg_print (emsg);
                  inventory[EQUIP_WIELD].tohit += randint (2);
                  inventory[EQUIP_WIELD].todam += randint (2);
                  inventory[EQUIP_WIELD].flags &= ~0x40000000UL;
                  calc_bonuses ();
                }
              ident = TRUE;
              break;
            case 2: /* Curse Weapon (exact moria.obj: -= randint(5)) */
              if (inventory[EQUIP_WIELD].tval > 0)
                {
                  vtype desc, emsg;
                  objdes_item (desc, &inventory[EQUIP_WIELD], FALSE);
                  sprintf (emsg, "Your %s glows black, then fades.", desc);
                  msg_print (emsg);
                  inventory[EQUIP_WIELD].tohit -= randint (5);
                  inventory[EQUIP_WIELD].todam -= randint (5);
                  inventory[EQUIP_WIELD].flags |= 0x40000000UL;
                  calc_bonuses ();
                }
              ident = TRUE;
              break;
            case 3: /* *Enchant Armor* (exact moria.obj: +randint(3)) */
              slot = 0;
              if ((inventory[EQUIP_BODY].flags & 0x40000000UL) != 0UL)
                slot = EQUIP_BODY;
              else if ((inventory[EQUIP_ARM].flags & 0x40000000UL) != 0UL)
                slot = EQUIP_ARM;
              else if ((inventory[EQUIP_OUTER].flags & 0x40000000UL) != 0UL)
                slot = EQUIP_OUTER;
              else if ((inventory[EQUIP_HANDS].flags & 0x40000000UL) != 0UL)
                slot = EQUIP_HANDS;
              else if ((inventory[EQUIP_HEAD].flags & 0x40000000UL) != 0UL)
                slot = EQUIP_HEAD;
              else if (inventory[EQUIP_BODY].tval > 0)
                slot = EQUIP_BODY;
              else if (inventory[EQUIP_ARM].tval > 0)
                slot = EQUIP_ARM;
              else if (inventory[EQUIP_HANDS].tval > 0)
                slot = EQUIP_HANDS;
              else if (inventory[EQUIP_HEAD].tval > 0)
                slot = EQUIP_HEAD;
              if (slot > 0)
                {
                  vtype desc, emsg;
                  objdes_item (desc, &inventory[slot], FALSE);
                  sprintf (emsg, "Your %s glows brightly, then fades.", desc);
                  msg_print (emsg);
                  inventory[slot].toac += randint (3);
                  inventory[slot].flags &= ~0x40000000UL;
                  calc_bonuses ();
                  prt_ac ();
                }
              ident = TRUE;
              break;
            case 4: /* Curse Armor (exact moria.obj: -= randint(5)) */
              slot = 0;
              if (inventory[EQUIP_BODY].tval > 0 && randint (4) == 1)
                slot = EQUIP_BODY;
              else if (inventory[EQUIP_ARM].tval > 0 && randint (3) == 1)
                slot = EQUIP_ARM;
              else if (inventory[EQUIP_OUTER].tval > 0 && randint (3) == 1)
                slot = EQUIP_OUTER;
              else if (inventory[EQUIP_HANDS].tval > 0 && randint (3) == 1)
                slot = EQUIP_HANDS;
              else if (inventory[EQUIP_HEAD].tval > 0 && randint (3) == 1)
                slot = EQUIP_HEAD;
              else if (inventory[EQUIP_BODY].tval > 0)
                slot = EQUIP_BODY;
              else if (inventory[EQUIP_ARM].tval > 0)
                slot = EQUIP_ARM;
              else if (inventory[EQUIP_OUTER].tval > 0)
                slot = EQUIP_OUTER;
              else if (inventory[EQUIP_HANDS].tval > 0)
                slot = EQUIP_HANDS;
              else if (inventory[EQUIP_HEAD].tval > 0)
                slot = EQUIP_HEAD;
              if (slot > 0)
                {
                  vtype desc, emsg;
                  objdes_item (desc, &inventory[slot], FALSE);
                  sprintf (emsg, "Your %s glows black, then fades.", desc);
                  msg_print (emsg);
                  inventory[slot].toac -= randint (5);
                  inventory[slot].flags |= 0x40000000UL;
                  calc_bonuses ();
                  prt_ac ();
                }
              ident = TRUE;
              break;
            case 5: /* Summon Undead */
              for (i = 0; i < randint (3); i++)
                {
                  summon_undead (char_row, char_col);
                }
              ident = TRUE;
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
  if (used_up)
    {
      gain_ident_exp (&inventory[item_val]);
      inven_destroy (item_val);
    }
}
