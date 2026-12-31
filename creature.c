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
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "externs.h"

void
update_mon (int monptr)
{
  monster_type *m;
  boolean vis;

  if (monptr < 1 || monptr > MAX_MALLOC)
    {
      return;
    }
  m = &m_list[monptr];
  if (m->mptr == 0)
    {
      return;
    }
  m->cdis = (worlint)distance (char_row, char_col, m->fy, m->fx);
  vis = FALSE;
  if (py.flags.blind < 1 && m->cdis <= MAX_SIGHT
      && panel_contains (m->fy, m->fx))
    {
      if (los (char_row, char_col, m->fy, m->fx))
        {
          if (cave[m->fy][m->fx].tl || cave[m->fy][m->fx].pl)
            {
              if ((c_list[m->mptr].cmove & 0x00010000UL) == 0UL
                  || py.flags.see_inv)
                {
                  vis = TRUE;
                }
            }
        }
    }
  if (m->ml != vis)
    {
      m->ml = vis;
      lite_spot (m->fy, m->fx);
      if (vis)
        {
          find_flag = FALSE;
          if (py.flags.rest > 0)
            {
              py.flags.rest = 0;
              prt_state ();
            }
          if (py.flags.search_flag)
            {
              py.flags.search_flag = FALSE;
              py.flags.status &= ~0x00000100UL;
              prt_state ();
            }
        }
    }
}

void
fix1_delete_monster (int j)
{
  int i, prev;

  if (j < 1 || j > MAX_MALLOC)
    {
      return;
    }
  if (in_bounds (m_list[j].fy, m_list[j].fx))
    {
      cave[m_list[j].fy][m_list[j].fx].cptr = 0;
      lite_spot (m_list[j].fy, m_list[j].fx);
    }
  prev = 0;
  i = muptr;
  while (i != 0)
    {
      if (i == j)
        {
          if (prev == 0)
            {
              muptr = m_list[i].nptr;
            }
          else
            {
              m_list[prev].nptr = m_list[i].nptr;
            }
          pushm (j);
          return;
        }
      prev = i;
      i = m_list[i].nptr;
    }
}

void
fix2_delete_monster (int j)
{
  fix1_delete_monster (j);
}
void
delete_monster (int j)
{
  fix1_delete_monster (j);
}

void
monster_death (int y, int x, u32 flags)
{
  /* Exact moria.obj proc_2001c: bit 25=object, bit 26=gold,
   * bits 27..31 = 60% / 90% / 1d2 / 2d2 / 4d3 drops */
  int dump = 0;

  if ((flags & 0x01000000UL) != 0UL)
    dump += 1;
  if ((flags & 0x02000000UL) != 0UL)
    dump += 2;
  if ((flags & 0x04000000UL) != 0UL && randint (100) < 60)
    summon_object (y, x, 1, dump);
  if ((flags & 0x08000000UL) != 0UL && randint (100) < 90)
    summon_object (y, x, 1, dump);
  if ((flags & 0x10000000UL) != 0UL)
    summon_object (y, x, randint (2), dump);
  if ((flags & 0x20000000UL) != 0UL)
    summon_object (y, x, damroll ("2d2"), dump);
  if ((flags & 0x40000000UL) != 0UL)
    summon_object (y, x, damroll ("4d3"), dump);
}

int
mon_take_hit (int monptr, int dam)
{
  monster_type *m;
  int m_idx;

  if (monptr < 1 || monptr > MAX_MALLOC)
    {
      return 0;
    }
  m = &m_list[monptr];
  m_idx = m->mptr;
  if (m_idx < 1 || m_idx > MAX_CREATURES)
    {
      return 0;
    }
  m->hp = (worlint)(m->hp - dam);
  m->csleep = 0;
  if (m->hp < 0)
    {
      int exp_gain;
      int my = m->fy;
      int mx = m->fx;
      u32 cmove = c_list[m_idx].cmove;

      monster_death (my, mx, cmove);
      /* Exact moria.obj proc_20211: round((c.level / py.lev) * c.mexp) */
      exp_gain = (int)((((double)c_list[m_idx].level
                         / (double)(py.misc.lev > 0 ? py.misc.lev : 1))
                        * (double)c_list[m_idx].mexp)
                       + 0.5);
      py.misc.exp += exp_gain;
      delete_monster (monptr);
      gain_level ();
      return m_idx;
    }
  return 0;
}

static void
teleport_this_monster (int monptr, int max_dis)
{
  int tries, ny, nx, oy, ox;
  monster_type *m = &m_list[monptr];

  oy = m->fy;
  ox = m->fx;
  for (tries = 0; tries < 200; tries++)
    {
      ny = randint (cur_height - 2) + 1;
      nx = randint (cur_width - 2) + 1;
      if (cave[ny][nx].fopen && cave[ny][nx].cptr == 0
          && !(ny == char_row && nx == char_col)
          && distance (oy, ox, ny, nx) <= max_dis)
        {
          cave[oy][ox].cptr = 0;
          m->fy = (worlint)ny;
          m->fx = (worlint)nx;
          cave[ny][nx].cptr = (worlint)monptr;
          m->ml = FALSE;
          lite_spot (oy, ox);
          update_mon (monptr);
          return;
        }
    }
}

static void
make_attack (int monptr)
{
  /* Exact moria.obj proc_28758: per-attack test_hit bases, protevil repel,
   * exact effects & messages */
  static const char *desc_verbs[14] = { "",
                                        "hits you.",
                                        "bites you.",
                                        "claws you.",
                                        "stings you.",
                                        "touches you.",
                                        "kicks you.",
                                        "gazes at you.",
                                        "breathes on you.",
                                        "spits on you.",
                                        "makes a horrible wail.",
                                        "embraces you.",
                                        "crawls on you.",
                                        "releases a cloud of spores." };
  monster_type *m = &m_list[monptr];
  creature_type *c = &c_list[m->mptr];
  vtype mname, msg, dmg_copy;
  char *tok;
  int ac;

  if (m->ml && py.flags.blind < 1
      && ((c->cmove & 0x00010000UL) == 0UL || py.flags.see_inv))
    {
      sprintf (mname, "The %s ", c->name);
    }
  else
    {
      strcpy (mname, "It ");
    }
  ac = py.misc.pac + py.misc.ptoac;

  strncpy (dmg_copy, c->damage, sizeof (dmg_copy) - 1);
  dmg_copy[sizeof (dmg_copy) - 1] = '\0';

  tok = strtok (dmg_copy, "|");
  while (tok != NULL && !death)
    {
      int att_type = 1, att_desc = 1;
      char dice[16];
      dice[0] = '\0';
      if (sscanf (tok, "%d %d %15s", &att_type, &att_desc, dice) >= 2)
        {
          boolean hit = FALSE;
          const char *extra_msg = NULL;
          int dam = (dice[0] != '\0') ? damroll (dice) : 0;

          /* Exact moria.obj Protection from Evil check */
          if (py.flags.protevil > 0 && (c->cdefense & 0x00008000UL) != 0UL
              && (int)c->level < py.misc.lev + 1)
            {
              sprintf (msg, "%sis repelled.", mname);
              msg_print (msg);
              tok = strtok (NULL, "|");
              continue;
            }

          switch (att_type)
            {
            case 1:
              if (test_hit (60, c->level, 0, ac))
                {
                  hit = TRUE;
                }
              break;
            case 2:
              if (test_hit (0, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg
                      = (!py.flags.sustain_str)
                            ? "You feel weaker."
                            : "You feel weaker for a moment, then it passes.";
                }
              break;
            case 3:
              if (test_hit (10, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg = "You feel confused.";
                }
              break;
            case 4:
              if (test_hit (10, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg = "You are suddenly afraid.";
                }
              break;
            case 5:
              if (test_hit (15, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg = "You are enveloped in flames.";
                }
              break;
            case 6:
              if (test_hit (10, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg = "You are covered in acid.";
                }
              break;
            case 7:
              if (test_hit (15, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg = "You are covered with frost.";
                }
              break;
            case 8:
              if (test_hit (15, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg = "Lightning strikes you.";
                }
              break;
            case 9:
              if (test_hit (5, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg = "A corrosive red gas swirls about you.";
                }
              break;
            case 10:
              if (test_hit (0, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg = "Your eyes begin to sting.";
                }
              break;
            case 11:
              if (test_hit (5, c->level, 0, ac) && py.flags.paralysis < 1)
                {
                  hit = TRUE;
                  if (py.flags.free_act)
                    {
                      extra_msg = "You are unaffected.";
                    }
                  else
                    {
                      py.flags.paralysis
                          = randint (c->level > 0 ? c->level : 1);
                      extra_msg = "You are paralyzed.";
                    }
                }
              break;
            case 12:
              if (test_hit (10, c->level, 0, py.misc.lev) && py.misc.au > 0)
                {
                  int base = py.misc.au / 10;
                  int stolen = ((base > 0) ? randint (base) : 1) + 25;
                  if (stolen > py.misc.au)
                    {
                      stolen = py.misc.au;
                    }
                  py.misc.au -= stolen;
                  hit = TRUE;
                  extra_msg = "Your purse feels lighter.";
                }
              break;
            case 13:
              if (test_hit (3, c->level, 0, py.misc.lev) && inven_ctr > 0)
                {
                  int ry, rx, tries, idx;
                  hit = TRUE;
                  extra_msg = "Your backpack feels lighter.";
                  for (tries = 0; tries < 500; tries++)
                    {
                      ry = randint (cur_height - 2) + 1;
                      rx = randint (cur_width - 2) + 1;
                      if (cave[ry][rx].fopen && cave[ry][rx].tptr == 0)
                        {
                          idx = randint (inven_ctr);
                          inven_drop (idx, ry, rx);
                          lite_spot (ry, rx);
                          break;
                        }
                    }
                }
              break;
            case 14:
              if (test_hit (10, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg = "You feel very sick.";
                }
              break;
            case 15:
              if (test_hit (1, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg
                      = (!py.flags.sustain_dex)
                            ? "You feel more clumsy."
                            : "You feel clumsy for a moment, then it passes.";
                }
              break;
            case 16:
              if (test_hit (1, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg = (!py.flags.sustain_con)
                                  ? "Your body feels weaker."
                                  : "Your body feels weaker for a moment.";
                }
              break;
            case 17:
              if (test_hit (1, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg = (!py.flags.sustain_int)
                                  ? "Your head feels fuzzy."
                                  : "Your head feels fuzzy, but soon clears.";
                }
              break;
            case 18:
              if (test_hit (1, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg = (!py.flags.sustain_wis)
                                  ? "You feel less wise."
                                  : "You feel less wise for a moment.";
                }
              break;
            case 19:
              if (test_hit (4, c->level, 0, ac))
                {
                  hit = TRUE;
                  extra_msg = "You are suddenly very cold.";
                }
              break;
            case 20:
              hit = TRUE;
              break;
            default:
              if (test_hit (60, c->level, 0, ac))
                {
                  hit = TRUE;
                }
              break;
            }

          if (hit)
            {
              if (att_desc >= 1 && att_desc <= 13)
                {
                  sprintf (msg, "%s%s", mname, desc_verbs[att_desc]);
                  msg_print (msg);
                }
              if (extra_msg != NULL)
                {
                  msg_print (extra_msg);
                }
              switch (att_type)
                {
                case 1:
                  take_hit (dam, c->name);
                  break;
                case 2:
                  take_hit (dam, c->name);
                  if (!py.flags.sustain_str)
                    {
                      py.stat.cstr = de_statp (py.stat.cstr);
                      prt_stat ("STR : ", py.stat.cstr, 7);
                      calc_bonuses ();
                    }
                  break;
                case 3:
                  py.flags.confused
                      += randint (c->level > 0 ? c->level : 1) + 2;
                  prt_confused ();
                  break;
                case 4:
                  py.flags.afraid += randint (c->level > 0 ? c->level : 1) + 2;
                  prt_afraid ();
                  break;
                case 5:
                  fire_dam (dam, c->name);
                  break;
                case 6:
                  acid_dam (dam, c->name);
                  break;
                case 7:
                  cold_dam (dam, c->name);
                  break;
                case 8:
                  light_dam (dam, c->name);
                  break;
                case 9:
                  corrode_gas (c->name);
                  take_hit (dam, c->name);
                  break;
                case 10:
                  py.flags.blind += randint (c->level > 0 ? c->level : 1) + 5;
                  prt_blind ();
                  move_light (char_row, char_col, char_row, char_col);
                  break;
                case 11:
                  break;
                case 12:
                  prt_gold ();
                  if (randint (2) == 1)
                    {
                      msg_print ("There is a puff of smoke!");
                      teleport_this_monster (monptr, 20);
                    }
                  break;
                case 13:
                  if (randint (2) == 1)
                    {
                      msg_print ("There is a puff of smoke!");
                      teleport_this_monster (monptr, 20);
                    }
                  break;
                case 14:
                  take_hit (dam, c->name);
                  py.flags.poisoned
                      += randint (c->level > 0 ? c->level : 1) + c->level;
                  prt_poisoned ();
                  break;
                case 15:
                  take_hit (dam, c->name);
                  if (!py.flags.sustain_dex)
                    {
                      py.stat.cdex = de_statp (py.stat.cdex);
                      prt_stat ("DEX : ", py.stat.cdex, 10);
                      calc_bonuses ();
                      prt_ac ();
                    }
                  break;
                case 16:
                  take_hit (dam, c->name);
                  if (!py.flags.sustain_con)
                    {
                      py.stat.ccon = de_statp (py.stat.ccon);
                      prt_stat ("CON : ", py.stat.ccon, 11);
                      calc_bonuses ();
                    }
                  break;
                case 17:
                  take_hit (dam, c->name);
                  if (!py.flags.sustain_int)
                    {
                      py.stat.cint = de_statp (py.stat.cint);
                      prt_stat ("INT : ", py.stat.cint, 8);
                      calc_bonuses ();
                    }
                  break;
                case 18:
                  take_hit (dam, c->name);
                  if (!py.flags.sustain_wis)
                    {
                      py.stat.cwis = de_statp (py.stat.cwis);
                      prt_stat ("WIS : ", py.stat.cwis, 9);
                      calc_bonuses ();
                    }
                  break;
                case 19:
                  lose_exp (dam);
                  break;
                case 20:
                  aggravate_monster (20);
                  break;
                default:
                  take_hit (dam, c->name);
                  break;
                }
            }
          else if (att_desc >= 1 && att_desc <= 6)
            {
              sprintf (msg, "%smisses you.", mname);
              msg_print (msg);
            }
        }
      tok = strtok (NULL, "|");
    }
}

static boolean
cast_monster_spell (int monptr)
{
  /* Exact moria.obj proc_2a02a */
  monster_type *m = &m_list[monptr];
  creature_type *c = &c_list[m->mptr];
  int freq, n_spells, chosen, s_list[24], b;
  u32 sp_mask;
  vtype mname, msg;

  freq = (int)(c->spells & 0x0000000FUL);
  if (freq == 0 || m->cdis > MAX_SIGHT
      || !los (char_row, char_col, m->fy, m->fx))
    {
      return FALSE;
    }
  if (randint (freq) != 1)
    {
      return FALSE;
    }

  sp_mask = c->spells & 0xFFFFFFF0UL;
  n_spells = 0;
  for (b = 5; b <= 24; b++)
    {
      if ((sp_mask & (1UL << (b - 1))) != 0UL)
        {
          s_list[n_spells++] = b;
        }
    }
  if (n_spells == 0)
    {
      return FALSE;
    }
  chosen = s_list[randint (n_spells) - 1];

  if (m->ml && py.flags.blind < 1
      && ((c->cmove & 0x00010000UL) == 0UL || py.flags.see_inv))
    {
      sprintf (mname, "The %s ", c->name);
    }
  else
    {
      strcpy (mname, "It ");
    }

  switch (chosen)
    {
    case 5: /* Blink (distance 3) */
      teleport_this_monster (monptr, 3);
      break;
    case 6: /* Teleport long (distance 20) */
      teleport_this_monster (monptr, 20);
      break;
    case 7: /* Teleport player to monster */
      sprintf (msg, "%scasts a spell.", mname);
      msg_print (msg);
      teleport_to (m->fy, m->fx);
      break;
    case 8: /* Cause light wounds: randint(9) */
      sprintf (msg, "%scasts a spell.", mname);
      msg_print (msg);
      take_hit (randint (9), "Magic.");
      break;
    case 9: /* Cause serious wounds: 4d9 */
      sprintf (msg, "%scasts a spell.", mname);
      msg_print (msg);
      take_hit (damroll ("4d9"), "Magic.");
      break;
    case 10: /* Hold person */
      if (py.flags.paralysis >= 1)
        {
          return TRUE;
        }
      sprintf (msg, "%scasts a spell.", mname);
      msg_print (msg);
      if (py.flags.free_act)
        {
          msg_print ("You are unaffected.");
        }
      else
        {
          py.flags.paralysis = randint (5) + 2;
        }
      break;
    case 11: /* Blindness */
      if (py.flags.blind >= 1)
        {
          return TRUE;
        }
      sprintf (msg, "%scasts a spell.", mname);
      msg_print (msg);
      py.flags.blind = randint (10) + 2;
      prt_blind ();
      move_light (char_row, char_col, char_row, char_col);
      break;
    case 12: /* Confusion */
      if (py.flags.confused >= 1)
        {
          return TRUE;
        }
      sprintf (msg, "%scasts a spell.", mname);
      msg_print (msg);
      py.flags.confused = randint (5) + 2;
      prt_confused ();
      break;
    case 13: /* Fear */
      if (py.flags.afraid >= 1)
        {
          return TRUE;
        }
      sprintf (msg, "%scasts a spell.", mname);
      msg_print (msg);
      py.flags.afraid = randint (5) + 2;
      prt_afraid ();
      break;
    case 14: /* Summon monster */
      sprintf (msg, "%smagically summons a monster!", mname);
      msg_print (msg);
      summon_monster (char_row, char_col, FALSE);
      break;
    case 15: /* Summon undead */
      sprintf (msg, "%smagically summons an undead!", mname);
      msg_print (msg);
      summon_undead (char_row, char_col);
      break;
    case 16: /* Slow person */
      sprintf (msg, "%scasts a spell.", mname);
      msg_print (msg);
      if (py.flags.slow == 0)
        {
          change_speed (1);
          prt_speed ();
        }
      py.flags.slow += randint (5) + 2;
      break;
    case 20: /* Breath lightning */
      sprintf (msg, "%sbreathes lightning.", mname);
      msg_print (msg);
      breath (1, char_row, char_col, m->hp, c->name);
      break;
    case 21: /* Breath gas */
      sprintf (msg, "%sbreathes gas.", mname);
      msg_print (msg);
      breath (2, char_row, char_col, m->hp, c->name);
      break;
    case 22: /* Breath acid */
      sprintf (msg, "%sbreathes acid.", mname);
      msg_print (msg);
      breath (3, char_row, char_col, m->hp, c->name);
      break;
    case 23: /* Breath frost */
      sprintf (msg, "%sbreathes frost.", mname);
      msg_print (msg);
      breath (4, char_row, char_col, m->hp, c->name);
      break;
    case 24: /* Breath fire */
      sprintf (msg, "%sbreathes fire.", mname);
      msg_print (msg);
      breath (5, char_row, char_col, m->hp, c->name);
      break;
    default:
      msg_print ("Creature cast unknown spell.");
      return FALSE;
    }
  return TRUE;
}

static void
multiply_monster (int monptr)
{
  int i, j, tries;
  monster_type *m = &m_list[monptr];

  if (mon_tot_mult >= 100)
    {
      return;
    }
  for (tries = 0; tries < 10; tries++)
    {
      i = m->fy + randint (3) - 2;
      j = m->fx + randint (3) - 2;
      if (in_bounds (i, j) && cave[i][j].fopen && cave[i][j].cptr == 0
          && !(i == char_row && j == char_col))
        {
          place_monster (i, j, m->mptr, FALSE);
          mon_tot_mult++;
          return;
        }
    }
}

static void
get_moves (int monptr, mm_type mm, int y, int x)
{
  /* Exact moria.obj proc_28455: 1.7321 (sqrt(3)) slope test & ay > ax
   * tie-breaking */
  int ay, ax, dy, dx, move_val;

  dy = m_list[monptr].fy - y;
  dx = m_list[monptr].fx - x;
  ay = (dy < 0) ? -dy : dy;
  ax = (dx < 0) ? -dx : dx;

  move_val = 0;
  if (dy < 0)
    move_val += 8;
  if (dx > 0)
    move_val += 4;
  if ((float)ay > (float)ax * 1.7321f)
    move_val += 2;
  else if ((float)ax > (float)ay * 1.7321f)
    move_val += 1;

  switch (move_val)
    {
    case 0:
      mm[1] = 9;
      if (ay > ax)
        {
          mm[2] = 8;
          mm[3] = 6;
          mm[4] = 7;
          mm[5] = 3;
        }
      else
        {
          mm[2] = 6;
          mm[3] = 8;
          mm[4] = 3;
          mm[5] = 7;
        }
      break;
    case 1:
    case 9:
      mm[1] = 6;
      mm[2] = (dy < 0) ? 3 : 9;
      mm[3] = (dy < 0) ? 9 : 3;
      mm[4] = (dy < 0) ? 2 : 8;
      mm[5] = (dy < 0) ? 8 : 2;
      break;
    case 2:
    case 6:
      mm[1] = 8;
      mm[2] = (dx < 0) ? 9 : 7;
      mm[3] = (dx < 0) ? 7 : 9;
      mm[4] = (dx < 0) ? 6 : 4;
      mm[5] = (dx < 0) ? 4 : 6;
      break;
    case 4:
      mm[1] = 7;
      if (ay > ax)
        {
          mm[2] = 8;
          mm[3] = 4;
          mm[4] = 9;
          mm[5] = 1;
        }
      else
        {
          mm[2] = 4;
          mm[3] = 8;
          mm[4] = 1;
          mm[5] = 9;
        }
      break;
    case 5:
    case 13:
      mm[1] = 4;
      /* Exact moria.obj proc_28455 case_5 quirk: mm[4..5] = 8,2 when dy < 0 */
      mm[2] = (dy < 0) ? 1 : 7;
      mm[3] = (dy < 0) ? 7 : 1;
      mm[4] = (dy < 0) ? 8 : 2;
      mm[5] = (dy < 0) ? 2 : 8;
      break;
    case 8:
      mm[1] = 3;
      if (ay > ax)
        {
          mm[2] = 2;
          mm[3] = 6;
          mm[4] = 1;
          mm[5] = 9;
        }
      else
        {
          mm[2] = 6;
          mm[3] = 2;
          mm[4] = 9;
          mm[5] = 1;
        }
      break;
    case 10:
    case 14:
      mm[1] = 2;
      /* Exact moria.obj proc_28455 case_7 quirk: 1,3,4,6 when dx < 0 */
      mm[2] = (dx < 0) ? 1 : 3;
      mm[3] = (dx < 0) ? 3 : 1;
      mm[4] = (dx < 0) ? 4 : 6;
      mm[5] = (dx < 0) ? 6 : 4;
      break;
    case 12:
      mm[1] = 1;
      if (ay > ax)
        {
          mm[2] = 2;
          mm[3] = 4;
          mm[4] = 3;
          mm[5] = 7;
        }
      else
        {
          mm[2] = 4;
          mm[3] = 2;
          mm[4] = 7;
          mm[5] = 3;
        }
      break;
    default:
      mm[1] = 5;
      mm[2] = 5;
      mm[3] = 5;
      mm[4] = 5;
      mm[5] = 5;
      break;
    }
}

static int mon_mult_turn = 0;

static void
move_one_monster (int monptr)
{
  /* Exact moria.obj proc_28032 + proc_29c17 */
  monster_type *m = &m_list[monptr];
  creature_type *c = &c_list[m->mptr];
  mm_type mm;
  int ny, nx, k;
  boolean rand_move = FALSE;

  /* Monster breeding (cmove bit 22): randint(100) < 10, mon_tot_mult < 100,
   * max 2 multiplications per turn (moria.obj proc_28032) */
  if ((c->cmove & 0x00200000UL) != 0UL && mon_tot_mult < 100
      && mon_mult_turn < 2 && randint (100) < 10)
    {
      multiply_monster (monptr);
      mon_mult_turn++;
    }

  /* Confused monster: moves randomly, 1/10 chance to recover per turn */
  if (m->confused)
    {
      rand_move = TRUE;
      if (randint (10) == 1)
        {
          m->confused = FALSE;
        }
    }
  else
    {
      /* Monster spellcasting / breath */
      if (cast_monster_spell (monptr))
        {
          return;
        }
    }

  /* Random movement bits 6 (75%), 5 (40%), 4 (20%) */
  if (!rand_move)
    {
      if ((c->cmove & 0x00000020UL) != 0UL && randint (100) < 75)
        {
          rand_move = TRUE;
        }
      else if ((c->cmove & 0x00000010UL) != 0UL && randint (100) < 40)
        {
          rand_move = TRUE;
        }
      else if ((c->cmove & 0x00000008UL) != 0UL && randint (100) < 20)
        {
          rand_move = TRUE;
        }
      else if ((c->cmove & 0x00000002UL) != 0UL)
        {
          if (randint (200) == 1)
            {
              rand_move = TRUE;
            }
        }
      else if ((c->cmove & 0x00000001UL) != 0UL)
        {
          /* Stationary monster: only attacks when adjacent */
          if (m->cdis >= 2)
            {
              return;
            }
        }
      else
        {
          return;
        }
    }

  if (rand_move)
    {
      for (k = 1; k <= 5; k++)
        {
          mm[k] = randint (9);
        }
    }
  else
    {
      get_moves (monptr, mm, char_row, char_col);
    }

  for (k = 1; k <= 5; k++)
    {
      boolean can_step;
      int t;
      ny = m->fy;
      nx = m->fx;
      if (!move_dir (mm[k], &ny, &nx))
        {
          continue;
        }
      if (cave[ny][nx].fval == boundry_wall.ftval)
        {
          continue;
        }
      t = cave[ny][nx].tptr;
      if (t > 0 && t_list[t].tval == 102 && t_list[t].subval == 99)
        {
          continue;
        }
      can_step = cave[ny][nx].fopen;
      if (!can_step && (c->cmove & 0x00040000UL) != 0UL)
        {
          can_step = TRUE;
        }
      if (!can_step && t > 0 && t_list[t].tval == 105
          && (c->cmove & 0x00020000UL) != 0UL)
        {
          if (m->ml || randint (4) == 1)
            {
              t_list[t] = door_list[1];
              cave[ny][nx].fopen = TRUE;
              lite_spot (ny, nx);
              can_step = TRUE;
            }
        }
      if (!can_step)
        {
          continue;
        }
      if (ny == char_row && nx == char_col)
        {
          if (!m->ml)
            {
              update_mon (monptr);
            }
          find_flag = FALSE;
          if (py.flags.search_flag)
            {
              py.flags.search_flag = FALSE;
              py.flags.status &= ~0x00000100UL;
              prt_state ();
            }
          make_attack (monptr);
          if (py.flags.confuse_monster)
            {
              vtype cmsg;
              msg_print ("Your hands stop glowing.");
              sprintf (cmsg, "The %s appears confused.", c->name);
              msg_print (cmsg);
              m->confused = TRUE;
              py.flags.confuse_monster = FALSE;
            }
          return;
        }
      if (cave[ny][nx].cptr > 0)
        {
          if (!(ny == m->fy && nx == m->fx))
            {
              if ((c->cmove & 0x00080000UL) != 0UL)
                {
                  /* Monster eats weaker/blocking monster */
                  delete_monster (cave[ny][nx].cptr);
                }
              else
                {
                  continue;
                }
            }
        }
      {
        int oy = m->fy, ox = m->fx;
        if (t > 0 && t_list[t].tval < 100 && (c->cmove & 0x00100000UL) != 0UL)
          {
            pusht (t);
            cave[ny][nx].tptr = 0;
          }
        cave[oy][ox].cptr = 0;
        m->fy = (worlint)ny;
        m->fx = (worlint)nx;
        cave[ny][nx].cptr = (worlint)monptr;
        m->ml = FALSE;
        lite_spot (oy, ox);
        update_mon (monptr);
        return;
      }
    }
}

void
creatures (boolean attack)
{
  int i, nxt, steps, s;

  mon_mult_turn = 0;

  i = muptr;
  while (i != 0 && !death && !moria_flag)
    {
      monster_type *m = &m_list[i];
      nxt = m->nptr;

      m->cdis = (worlint)distance (char_row, char_col, m->fy, m->fx);
      if (attack)
        {
          steps = movement_rate ((int)m->cspeed);
          for (s = 0; s < steps && !death && !moria_flag; s++)
            {
              if (m->cdis <= (int)c_list[m->mptr].aaf)
                {
                  if (m->csleep > 0)
                    {
                      if (py.flags.aggravate)
                        {
                          m->csleep = 0;
                        }
                      else if (randint (10) > py.misc.stl)
                        {
                          int wake = 75 / (m->cdis > 0 ? m->cdis : 1);
                          m->csleep = (worlint)(m->csleep - wake);
                          if (m->csleep < 0)
                            {
                              m->csleep = 0;
                            }
                        }
                    }
                  if (m->csleep == 0)
                    {
                      move_one_monster (i);
                      m->cdis = (worlint)distance (char_row, char_col, m->fy,
                                                   m->fx);
                    }
                }
            }
        }
      update_mon (i);
      i = nxt;
    }
}
