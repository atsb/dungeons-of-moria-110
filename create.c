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
#include <ctype.h>

#include "types.h"
#include "externs.h"

static int
roll_stat (void)
{
  int v = randint (5) + randint (5) + randint (5) + 3;
  if (v == 18)
    {
      v += randint (100);
    }
  return v;
}

/* Exact moria.obj proc_189c7: triangular loop-index racial stat adjustment */
static int
adjust_race_stat (int stat, int adj)
{
  int i;

  if (adj > 0)
    {
      for (i = 1; i <= adj; i++)
        {
          if (stat >= 18 && stat < 109)
            {
              stat += 10 * i;
            }
          else
            {
              stat += i;
            }
          if (stat > 118)
            {
              stat = 118;
            }
        }
    }
  else if (adj < 0)
    {
      for (i = 1; i <= -adj; i++)
        {
          if (stat >= 19 && stat <= 28)
            {
              stat = 18;
            }
          else if (stat > 28)
            {
              stat -= 10 * i;
            }
          else
            {
              stat -= i;
            }
        }
    }
  return stat;
}

static void
apply_race_stats (int r_idx, boolean is_male)
{
  race_type *rp = &race[r_idx];
  int smax;

  py.misc.prace = r_idx;
  strcpy (py.misc.race, rp->trace);
  strcpy (py.misc.sex, is_male ? "Male" : "Female");

  py.stat.str = adjust_race_stat (roll_stat (), rp->str_adj);
  py.stat.intel = adjust_race_stat (roll_stat (), rp->int_adj);
  py.stat.wis = adjust_race_stat (roll_stat (), rp->wis_adj);
  py.stat.dex = adjust_race_stat (roll_stat (), rp->dex_adj);
  py.stat.con = adjust_race_stat (roll_stat (), rp->con_adj);
  py.stat.chr = adjust_race_stat (roll_stat (), rp->chr_adj);

  smax = is_male ? rp->m_str_max : rp->f_str_max;
  if (py.stat.str > smax)
    {
      py.stat.str = smax;
    }
  if (py.stat.intel > rp->int_max)
    {
      py.stat.intel = rp->int_max;
    }
  if (py.stat.wis > rp->wis_max)
    {
      py.stat.wis = rp->wis_max;
    }
  if (py.stat.dex > rp->dex_max)
    {
      py.stat.dex = rp->dex_max;
    }
  if (py.stat.con > rp->con_max)
    {
      py.stat.con = rp->con_max;
    }
  if (py.stat.chr > rp->chr_max)
    {
      py.stat.chr = rp->chr_max;
    }

  py.stat.cstr = py.stat.str;
  py.stat.cint = py.stat.intel;
  py.stat.cwis = py.stat.wis;
  py.stat.cdex = py.stat.dex;
  py.stat.ccon = py.stat.con;
  py.stat.cchr = py.stat.chr;

  py.misc.age = rp->b_age + randint (rp->m_age > 0 ? rp->m_age : 1);
  if (is_male)
    {
      py.misc.ht = randnor (rp->m_b_ht, rp->m_m_ht);
      py.misc.wt = randnor (rp->m_b_wt, rp->m_m_wt);
    }
  else
    {
      py.misc.ht = randnor (rp->f_b_ht, rp->f_m_ht);
      py.misc.wt = randnor (rp->f_b_wt, rp->f_m_wt);
    }

  py.misc.disarm = rp->b_dis + toac_adj ();
  py.misc.srh = rp->srh;
  py.misc.stl = rp->stl;
  py.misc.fos = rp->fos;
  py.misc.bth = rp->bth;
  py.misc.bthb = rp->bthb;
  py.misc.save = 0;
  py.misc.hitdie = 0;
  py.misc.lev = 1;
  py.misc.exp = 0;
  py.misc.au = 0;
  py.misc.sc = randnor (50, 10);
  py.flags.food = PLAYER_FOOD_FULL;
  py.flags.food_digested = 2;
  calc_bonuses ();
}

static void
apply_class_stats (int c_idx)
{
  int i;
  class_type *cp = &class_list[c_idx];

  py.misc.pclass = c_idx;
  pclass = c_idx;
  strcpy (py.misc.tclass, cp->title);
  strcpy (py.misc.title, player_title[c_idx][1].title);
  py.misc.expfact = 1.0f;

  py.misc.bth += cp->mbth;
  py.misc.bthb += cp->mbthb;
  py.misc.srh += cp->msrh;
  py.misc.disarm += cp->mdis;
  py.misc.fos += cp->mfos;
  py.misc.stl += cp->mstl;
  py.misc.hitdie = (int)cp->adj_hd;

  /* Exact moria.obj proc_18bcc: HP computed BEFORE class stat bonuses, no floor */
  py.misc.chp = cp->adj_hd + (float)con_adj ();
  py.misc.mhp = (int)py.misc.chp;

  /* Exact class stat bonuses from create.inc get_class */
  switch (c_idx)
    {
    case 1: /* Warrior */
      py.stat.str = adjust_stat (py.stat.str, 2);
      py.stat.con = adjust_stat (py.stat.con, 1);
      break;
    case 2: /* Mage */
      py.stat.intel = adjust_stat (py.stat.intel, 2);
      py.stat.dex = adjust_stat (py.stat.dex, 2);
      break;
    case 3: /* Priest */
      py.stat.wis = adjust_stat (py.stat.wis, 2);
      py.stat.con = adjust_stat (py.stat.con, 1);
      break;
    case 4: /* Rogue */
      py.stat.dex = adjust_stat (py.stat.dex, 2);
      py.stat.str = adjust_stat (py.stat.str, 1);
      break;
    case 5: /* Ranger (exact moria.obj: +2 CON, +1 INT, +1 DEX) */
      py.stat.con = adjust_stat (py.stat.con, 2);
      py.stat.intel = adjust_stat (py.stat.intel, 1);
      py.stat.dex = adjust_stat (py.stat.dex, 1);
      break;
    case 6: /* Paladin (exact moria.obj: +2 CHR, +1 WIS, +1 STR, +1 CON) */
      py.stat.chr = adjust_stat (py.stat.chr, 2);
      py.stat.wis = adjust_stat (py.stat.wis, 1);
      py.stat.str = adjust_stat (py.stat.str, 1);
      py.stat.con = adjust_stat (py.stat.con, 1);
      break;
    default:
      break;
    }
  py.stat.cstr = py.stat.str;
  py.stat.cint = py.stat.intel;
  py.stat.cwis = py.stat.wis;
  py.stat.cdex = py.stat.dex;
  py.stat.ccon = py.stat.con;
  py.stat.cchr = py.stat.chr;

  for (i = 1; i <= MAX_SPELLS; i++)
    {
      magic_spell[c_idx][i].learned = FALSE;
    }
  if (cp->mspell)
    {
      calc_mana (int_adj ());
    }
  else if (cp->pspell)
    {
      calc_mana (wis_adj ());
    }
  else
    {
      py.misc.mana = 0;
      py.misc.cmana = 0.0f;
    }
  calc_bonuses ();
}

void
create_character (void)
{
  int i, r_idx, c_idx, col, row;
  int avail[MAX_CLASS + 1], n_avail;
  boolean is_male;
  char ch;
  vtype line;

  memset (&py, 0, sizeof (py));
  put_character ();

  /* 1. choose_race (verbatim from create.inc) */
  put_buffer ("Choose a race:", 21, 3);
  row = 22;
  col = 3;
  for (i = 1; i <= MAX_RACES; i++)
    {
      sprintf (line, "%c) %s", (char)('a' + i - 1), race[i].trace);
      put_buffer (line, row, col);
      col += 15;
      if (col > 70)
        {
          col = 3;
          row++;
        }
    }
  r_idx = 0;
  while (r_idx < 1 || r_idx > MAX_RACES)
    {
      inkey_exit (&ch);
      ch = (char)tolower ((unsigned char)ch);
      if (ch >= 'a' && ch < (char)('a' + MAX_RACES))
        {
          r_idx = (ch - 'a') + 1;
        }
    }
  strcpy (py.misc.race, race[r_idx].trace);
  put_buffer (py.misc.race, 4, 15);
  clear_screen (21, 1);

  /* 2. get_sex (verbatim from create.inc) */
  put_buffer ("Choose a sex:   M)ale   or   F)emale", 22, 3);
  is_male = TRUE;
  for (;;)
    {
      inkey_exit (&ch);
      ch = (char)tolower ((unsigned char)ch);
      if (ch == 'm')
        {
          is_male = TRUE;
          strcpy (py.misc.sex, "Male");
          put_buffer ("Male", 5, 15);
          break;
        }
      if (ch == 'f')
        {
          is_male = FALSE;
          strcpy (py.misc.sex, "Female");
          put_buffer ("Female", 5, 15);
          break;
        }
    }
  clear_screen (21, 1);

  /* 3. get_stats & get_ahw -> put_misc1 & put_stats */
  apply_race_stats (r_idx, is_male);
  put_misc1 ();
  put_stats ();

  /* 4. get_class (verbatim from create.inc) */
  put_buffer ("Choose a class:", 21, 3);
  row = 22;
  col = 3;
  n_avail = 0;
  for (i = 1; i <= MAX_CLASS; i++)
    {
      if (race[r_idx].tclass[i])
        {
          n_avail++;
          avail[n_avail] = i;
          sprintf (line, "%c) %s", (char)('a' + n_avail - 1),
                   class_list[i].title);
          put_buffer (line, row, col);
          col += 15;
          if (col > 70)
            {
              col = 3;
              row++;
            }
        }
    }
  if (n_avail == 0)
    {
      n_avail = 1;
      avail[1] = 1;
    }
  c_idx = 0;
  while (c_idx == 0)
    {
      inkey_exit (&ch);
      ch = (char)tolower ((unsigned char)ch);
      if (ch >= 'a' && ch < (char)('a' + n_avail))
        {
          c_idx = avail[(ch - 'a') + 1];
        }
    }
  apply_class_stats (c_idx);
  put_buffer (py.misc.tclass, 6, 15);
  clear_screen (21, 1);

  /* 5. Update stats + misc2 + misc3 */
  put_stats ();
  put_misc2 ();
  put_misc3 ();

  /* 6. get_char_name (verbatim from create.inc) */
  put_buffer ("Enter your player's name  [press <RETURN> when finished]", 22,
              3);
  if (!get_string (py.misc.name, 3, 15, 24))
    {
      py.misc.name[0] = '\0';
    }
  clear_screen (21, 1);
  pause_line (24);
}
