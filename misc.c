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
#include <math.h>
#include <curses.h>

#include "types.h"
#include "externs.h"

static double
vax_f_round (double x)
{
  int neg, exp;
  double m, r;

  if (x == 0.0)
    {
      return 0.0;
    }
  neg = (x < 0.0) ? 1 : 0;
  if (neg)
    {
      x = -x;
    }
  /* Exact VAX F-float: 24-bit significand in [0.5, 1.0), bias 128,
   * round-half-away-from-zero */
  m = frexp (x, &exp);
  r = floor (m * 16777216.0 + 0.5);
  if (r >= 16777216.0)
    {
      r *= 0.5;
      exp++;
    }
  if (exp < -127)
    {
      return 0.0;
    }
  r = ldexp (r / 16777216.0, exp);
  return neg ? -r : r;
}

static double
rand_real (void)
{
  /* Exact VAX/VMS MTH$RANDOM(seed): 69069*seed+1, top 24 bits as VAX F-float
   */
  seed = (seed * 69069UL + 1UL) & 0xFFFFFFFFUL;
  return vax_f_round ((double)(seed >> 8) / 16777216.0);
}

int
randint (int maxval)
{
  double r, f;

  if (maxval <= 1)
    {
      return 1;
    }
  r = rand_real ();
  f = vax_f_round (vax_f_round ((double)maxval) * r);
  return (int)f + 1;
}

int
randnor (int mean, int stand)
{
  /* Exact VAX F-float literal 0x41C9 0x0E56 = 13176406 / 2^21 at moria.obj
   * 0x07917 */
  static const double vax_f_6_283 = 13176406.0 / 2097152.0;
  double u1, u2, r0, r5;

  if (stand <= 0)
    {
      return mean;
    }
  u1 = rand_real ();
  if (u1 <= 0.0)
    {
      u1 = 1.0 / 16777216.0;
    }
  r0 = vax_f_round (log (u1));  /* MTH$ALOG_R5 */
  r0 = vax_f_round (r0 * 2.0);  /* MULF2 #F(2.0), R0 */
  r0 = -r0;                     /* MNEGF R0, R0 */
  r5 = vax_f_round (sqrt (r0)); /* MTH$SQRT_R3 */
  u2 = rand_real ();
  r0 = vax_f_round (u2 * vax_f_6_283); /* MULF2 #F(6.283), R0 */
  r0 = vax_f_round (cos (r0));         /* MTH$COS_R4 */
  r0 = vax_f_round (r0 * r5);          /* MULF2 R5, R0 */
  r0 = vax_f_round (vax_f_round ((double)stand) * r0); /* CVTLF; MULF2 */
  return mean + (int)r0;                               /* CVTFL; ADDL2 */
}

int
bit_pos (u32 *test)
{
  int i;
  u32 mask;

  mask = 1UL;
  for (i = 1; i <= 32; i++)
    {
      if ((*test & mask) != 0UL)
        {
          *test &= ~mask;
          return i;
        }
      mask <<= 1;
    }
  return 0;
}

boolean
in_bounds (int y, int x)
{
  /* Exact moria.obj proc_07993: strictly inside outer boundary walls */
  return (y > 1 && y < cur_height - 1 && x > 1 && x < cur_width - 1) ? TRUE
                                                                     : FALSE;
}

int
distance (int y1, int x1, int y2, int x2)
{
  int dy, dx;

  dy = y1 - y2;
  dx = x1 - x2;
  return (int)(sqrt ((double)(dy * dy + dx * dx)) + 0.5);
}

boolean
los (int y1, int x1, int y2, int x2)
{
  /* Exact moria.obj proc_08217: dual-offset (+/-0.1) float raycaster */
  int ty, tx, tmp;
  float slp, f;

  ty = y1 - y2;
  tx = x1 - x2;
  if (ty != 0 || tx != 0)
    {
      if (ty < 0)
        {
          if (tx < 0)
            {
              if (-ty > -tx)
                {
                  slp = (float)tx / (float)ty;
                  f = (float)x2;
                  for (tmp = y2 - 1; tmp >= y1; tmp--)
                    {
                      f -= slp;
                      if (!cave[tmp][(int)(f - 0.1f + 0.5f)].fopen
                          && !cave[tmp][(int)(f + 0.1f + 0.5f)].fopen)
                        return FALSE;
                    }
                }
              else
                {
                  slp = (float)ty / (float)tx;
                  f = (float)y2;
                  for (tmp = x2 - 1; tmp >= x1; tmp--)
                    {
                      f -= slp;
                      if (!cave[(int)(f - 0.1f + 0.5f)][tmp].fopen
                          && !cave[(int)(f + 0.1f + 0.5f)][tmp].fopen)
                        return FALSE;
                    }
                }
            }
          else if (tx > 0)
            {
              if (-ty > tx)
                {
                  slp = (float)tx / (float)ty;
                  f = (float)x2;
                  for (tmp = y2 - 1; tmp >= y1; tmp--)
                    {
                      f -= slp;
                      if (!cave[tmp][(int)(f - 0.1f + 0.5f)].fopen
                          && !cave[tmp][(int)(f + 0.1f + 0.5f)].fopen)
                        return FALSE;
                    }
                }
              else
                {
                  slp = (float)ty / (float)tx;
                  f = (float)y2;
                  for (tmp = x2 + 1; tmp <= x1; tmp++)
                    {
                      f += slp;
                      if (!cave[(int)(f - 0.1f + 0.5f)][tmp].fopen
                          && !cave[(int)(f + 0.1f + 0.5f)][tmp].fopen)
                        return FALSE;
                    }
                }
            }
          else
            {
              for (tmp = y2 - 1; tmp >= y1; tmp--)
                if (!cave[tmp][x1].fopen)
                  return FALSE;
            }
        }
      else if (ty > 0)
        {
          if (tx < 0)
            {
              if (ty > -tx)
                {
                  slp = (float)tx / (float)ty;
                  f = (float)x2;
                  for (tmp = y2 + 1; tmp <= y1; tmp++)
                    {
                      f += slp;
                      if (!cave[tmp][(int)(f - 0.1f + 0.5f)].fopen
                          && !cave[tmp][(int)(f + 0.1f + 0.5f)].fopen)
                        return FALSE;
                    }
                }
              else
                {
                  slp = (float)ty / (float)tx;
                  f = (float)y2;
                  for (tmp = x2 - 1; tmp >= x1; tmp--)
                    {
                      f -= slp;
                      if (!cave[(int)(f - 0.1f + 0.5f)][tmp].fopen
                          && !cave[(int)(f + 0.1f + 0.5f)][tmp].fopen)
                        return FALSE;
                    }
                }
            }
          else if (tx > 0)
            {
              if (ty > tx)
                {
                  slp = (float)tx / (float)ty;
                  f = (float)x2;
                  for (tmp = y2 + 1; tmp <= y1; tmp++)
                    {
                      f += slp;
                      if (!cave[tmp][(int)(f - 0.1f + 0.5f)].fopen
                          && !cave[tmp][(int)(f + 0.1f + 0.5f)].fopen)
                        return FALSE;
                    }
                }
              else
                {
                  slp = (float)ty / (float)tx;
                  f = (float)y2;
                  for (tmp = x2 + 1; tmp <= x1; tmp++)
                    {
                      f += slp;
                      if (!cave[(int)(f - 0.1f + 0.5f)][tmp].fopen
                          && !cave[(int)(f + 0.1f + 0.5f)][tmp].fopen)
                        return FALSE;
                    }
                }
            }
          else
            {
              for (tmp = y2 + 1; tmp <= y1; tmp++)
                if (!cave[tmp][x1].fopen)
                  return FALSE;
            }
        }
      else
        {
          if (tx < 0)
            {
              for (tmp = x2 - 1; tmp >= x1; tmp--)
                if (!cave[y1][tmp].fopen)
                  return FALSE;
            }
          else
            {
              for (tmp = x2 + 1; tmp <= x1; tmp++)
                if (!cave[y1][tmp].fopen)
                  return FALSE;
            }
        }
    }
  return TRUE;
}

int
damroll (const char *dice)
{
  int num, sides, total, i;

  if (dice == NULL || dice[0] == '\0')
    {
      return 0;
    }
  num = 0;
  sides = 0;
  if (sscanf (dice, "%dd%d", &num, &sides) != 2)
    {
      return 0;
    }
  if (num <= 0 || sides <= 0)
    {
      return 0;
    }
  total = 0;
  for (i = 0; i < num; i++)
    {
      total += randint (sides);
    }
  return total;
}

int
max_hp (const char *hp_str)
{
  int num, sides;

  if (hp_str == NULL)
    {
      return 1;
    }
  num = 0;
  sides = 0;
  if (sscanf (hp_str, "%dd%d", &num, &sides) != 2)
    {
      return 1;
    }
  return (num * sides > 0) ? (num * sides) : 1;
}

void
sort_objects (void)
{
  int gap, i, j, k;
  treasure_type tmp;

  gap = MAX_DUN_OBJ / 2;
  while (gap > 0)
    {
      for (i = gap + 1; i <= MAX_DUN_OBJ; i++)
        {
          j = i - gap;
          while (j > 0)
            {
              k = j + gap;
              if (object_list[j].level > object_list[k].level)
                {
                  tmp = object_list[j];
                  object_list[j] = object_list[k];
                  object_list[k] = tmp;
                  j -= gap;
                }
              else
                {
                  j = 0;
                }
            }
        }
      gap /= 2;
    }
}

void
init_m_level (void)
{
  int i, j;

  for (j = 0; j <= MAX_MONS_LEVEL; j++)
    {
      m_level[j] = 0;
    }
  for (i = 1; i <= MAX_CREATURES; i++)
    {
      j = c_list[i].level;
      if (j < 0)
        {
          j = 0;
        }
      if (j > MAX_MONS_LEVEL)
        {
          j = MAX_MONS_LEVEL;
        }
      m_level[j]++;
    }
  for (j = 1; j <= MAX_MONS_LEVEL; j++)
    {
      m_level[j] += m_level[j - 1];
    }
}

void
init_t_level (void)
{
  int i, j;

  for (j = 0; j <= MAX_OBJ_LEVEL; j++)
    {
      t_level[j] = 0;
    }
  for (i = 1; i <= MAX_DUN_OBJ; i++)
    {
      j = object_list[i].level;
      if (j < 0)
        {
          j = 0;
        }
      if (j > MAX_OBJ_LEVEL)
        {
          j = MAX_OBJ_LEVEL;
        }
      t_level[j]++;
    }
  for (j = 1; j <= MAX_OBJ_LEVEL; j++)
    {
      t_level[j] += t_level[j - 1];
    }
}

void
init_passwords (void)
{
  /* Exact moria.obj proc_0c5ea ($LOCAL+0x107..0x1c7):
   * password1 = "IamWIZARD   ", password2 = "*IamGOD*    " */
  static const int w1a[12] = { 55, 23, 76, 31, 68, 45, 29, 11, 63, 20, 15, 9 };
  static const int w1b[12] = { 18, 74, 33, 56, 5, 45, 36, 71, 5, 12, 17, 23 };
  static const int w2a[12] = { 33, 58, 22, 13, 69, 35, 17, 27, 11, 19, 9, 6 };
  static const int w2b[12] = { 9, 15, 75, 96, 2, 44, 51, 15, 21, 13, 23, 26 };
  int i;

  for (i = 0; i < 12; i++)
    {
      password1[i] = (char)(w1a[i] + w1b[i]);
      password2[i] = (char)(w2a[i] + w2b[i]);
    }
  password1[12] = '\0';
  password2[12] = '\0';
}

boolean
check_pswd (void)
{
  int i = 0;
  char x;
  char tpw[13];

  memset (tpw, ' ', 12);
  tpw[12] = '\0';
  prt ("Password : ", 1, 1);
  do
    {
      inkey (&x);
      if (x != '\r' && x != '\n')
        {
          tpw[i++] = x;
        }
    }
  while (i < 12 && x != '\r' && x != '\n');
  msg_flag = 0;
  erase_line (msg_line, msg_line);
  if (strcmp (tpw, password1) == 0)
    {
      wizard1 = TRUE;
      return TRUE;
    }
  if (strcmp (tpw, password2) == 0)
    {
      wizard1 = TRUE;
      wizard2 = TRUE;
      return TRUE;
    }
  return FALSE;
}

boolean
check_time (void)
{
  FILE *fp;
  vtype line;
  int day, hr;
  static const char *day_tags[8]
      = { "", "SUN:", "MON:", "TUE:", "WED:", "THU:", "FRI:", "SAT:" };

  fp = fopen (MORIA_HOU, "r");
  if (fp == NULL)
    {
      return TRUE;
    }
  day = get_day ();
  hr = get_hour ();
  if (day < 1 || day > 7)
    {
      day = 1;
    }
  if (hr < 0 || hr > 23)
    {
      hr = 12;
    }
  while (fgets (line, sizeof (line), fp) != NULL)
    {
      if (strncmp (line, day_tags[day], 4) == 0
          && (int)strlen (line) >= 4 + hr + 1)
        {
          char c = line[4 + hr];
          fclose (fp);
          return (c == 'X' || c == 'x') ? TRUE : FALSE;
        }
    }
  fclose (fp);
  return TRUE;
}

void
popt (int *x)
{
  int i;

  for (i = 1; i <= MAX_TALLOC; i++)
    {
      if (t_list[i].tval == 0)
        {
          *x = i;
          if (i > tcptr)
            {
              tcptr = i;
            }
          return;
        }
    }
  compact_treasures ();
  for (i = 1; i <= MAX_TALLOC; i++)
    {
      if (t_list[i].tval == 0)
        {
          *x = i;
          return;
        }
    }
  *x = 1;
}

void
pusht (int x)
{
  if (x >= 1 && x <= MAX_TALLOC)
    {
      t_list[x] = blank_treasure;
    }
}

void
popm (int *x)
{
  int i;

  for (i = 1; i <= MAX_MALLOC; i++)
    {
      if (m_list[i].mptr == 0)
        {
          *x = i;
          if (i > mfptr)
            {
              mfptr = i;
            }
          return;
        }
    }
  compact_monsters ();
  for (i = 1; i <= MAX_MALLOC; i++)
    {
      if (m_list[i].mptr == 0)
        {
          *x = i;
          return;
        }
    }
  msg_print ("*** ERROR: Monster heap size too small ***");
  msg_print (" ");
  *x = 1;
}

void
pushm (int x)
{
  if (x >= 1 && x <= MAX_MALLOC)
    {
      m_list[x] = blank_monster;
    }
}

void
compact_monsters (void)
{
  int cur_dis, i, prev, nxt;

  cur_dis = 66;
  while (cur_dis >= 10)
    {
      prev = 0;
      i = muptr;
      while (i != 0)
        {
          nxt = m_list[i].nptr;
          if (m_list[i].cdis > cur_dis && randint (3) == 1)
            {
              if (in_bounds (m_list[i].fy, m_list[i].fx))
                {
                  cave[m_list[i].fy][m_list[i].fx].cptr = 0;
                }
              if (prev == 0)
                {
                  muptr = nxt;
                }
              else
                {
                  m_list[prev].nptr = (wordint)nxt;
                }
              pushm (i);
            }
          else
            {
              prev = i;
            }
          i = nxt;
        }
      cur_dis -= 6;
    }
}

void
compact_treasures (void)
{
  /* Exact moria.obj proc_084c1 */
  int y, x, t, deleted = 0;
  vtype msg;

  msg_print ("WARNING: Treasure heap size exceeded.");
  msg_print ("Corrective action being taken...");
  do
    {
      for (y = 1; y <= cur_height; y++)
        {
          for (x = 1; x <= cur_width; x++)
            {
              t = cave[y][x].tptr;
              if (t > 0 && t <= MAX_TALLOC)
                {
                  boolean del = FALSE;
                  int tv = t_list[t].tval;
                  if (tv == 102)
                    {
                      if (t_list[t].subval == 1 || t_list[t].subval == 6
                          || randint (5) == 1)
                        {
                          del = TRUE;
                        }
                    }
                  else if (tv == 103)
                    {
                      del = TRUE;
                    }
                  else if (tv == 104 || tv == 105)
                    {
                      if (randint (5) == 1)
                        {
                          del = TRUE;
                        }
                    }
                  else if (randint (10) == 1)
                    {
                      del = TRUE;
                    }
                  if (del)
                    {
                      cave[y][x].fopen = TRUE;
                      pusht (t);
                      cave[y][x].tptr = 0;
                      deleted++;
                      if (panel_contains (y, x)
                          && (cave[y][x].tl || cave[y][x].pl || cave[y][x].fm))
                        {
                          lite_spot (y, x);
                        }
                    }
                }
            }
        }
    }
  while (deleted <= 70);
  sprintf (msg, "%d objects were deleted.", deleted);
  msg_print (msg);
}

int
next_to4 (int y, int x, obj_set group_set)
{
  int c;

  c = 0;
  if (y > 1 && SET_IN (group_set, cave[y - 1][x].fval))
    {
      c++;
    }
  if (y < cur_height && SET_IN (group_set, cave[y + 1][x].fval))
    {
      c++;
    }
  if (x > 1 && SET_IN (group_set, cave[y][x - 1].fval))
    {
      c++;
    }
  if (x < cur_width && SET_IN (group_set, cave[y][x + 1].fval))
    {
      c++;
    }
  return c;
}

int
next_to8 (int y, int x, obj_set group_set)
{
  int i, j, c;

  c = 0;
  for (i = y - 1; i <= y + 1; i++)
    {
      for (j = x - 1; j <= x + 1; j++)
        {
          if (in_bounds (i, j) && SET_IN (group_set, cave[i][j].fval))
            {
              c++;
            }
        }
    }
  return c;
}

void
place_monster (int y, int x, int z, boolean slp)
{
  int cur_pos;

  if (!in_bounds (y, x) || z < 1 || z > MAX_CREATURES)
    {
      return;
    }
  if (cave[y][x].cptr != 0 || !cave[y][x].fopen)
    {
      return;
    }
  popm (&cur_pos);
  if (cur_pos == 0)
    {
      return;
    }
  m_list[cur_pos].fy = (worlint)y;
  m_list[cur_pos].fx = (worlint)x;
  m_list[cur_pos].mptr = (wordint)z;
  m_list[cur_pos].nptr = (wordint)muptr;
  muptr = cur_pos;
  m_list[cur_pos].hp = (worlint)damroll (c_list[z].hd);
  if (m_list[cur_pos].hp < 1)
    {
      m_list[cur_pos].hp = 1;
    }
  m_list[cur_pos].cspeed = (worlint)(c_list[z].speed + py.flags.speed);
  m_list[cur_pos].csleep
      = (slp && c_list[z].sleep > 0) ? (worlint)randint (c_list[z].sleep) : 0;
  m_list[cur_pos].cdis = (worlint)distance (char_row, char_col, y, x);
  m_list[cur_pos].ml = FALSE;
  m_list[cur_pos].confused = FALSE;
  cave[y][x].cptr = (worlint)cur_pos;
}

static int
get_mons_num (int level)
{
  int i, j;

  if (randint (250) <= level)
    {
      level = MAX_MONS_LEVEL;
    }
  if (level < 1)
    {
      level = 1;
    }
  if (level > MAX_MONS_LEVEL)
    {
      level = MAX_MONS_LEVEL;
    }
  i = m_level[level];
  if (i < 1)
    {
      i = 1;
    }
  j = randint (i);
  if (j > MAX_CREATURES)
    {
      j = MAX_CREATURES;
    }
  return j;
}

void
alloc_monster (obj_set alloc_set, int num, int dis, boolean slp)
{
  int i, y, x, tries, z;

  for (i = 0; i < num; i++)
    {
      for (tries = 0; tries < 500; tries++)
        {
          y = randint (cur_height - 2) + 1;
          x = randint (cur_width - 2) + 1;
          if (SET_IN (alloc_set, cave[y][x].fval) && cave[y][x].cptr == 0
              && cave[y][x].tptr == 0
              && distance (y, x, char_row, char_col) > dis)
            {
              z = get_mons_num (dun_level);
              place_monster (y, x, z, slp);
              break;
            }
        }
    }
}

static int
get_obj_num (int level)
{
  int i, j;

  if (level < 1)
    {
      level = 1;
    }
  if (level > MAX_OBJ_LEVEL)
    {
      level = MAX_OBJ_LEVEL;
    }
  if (randint (20) == 1)
    {
      level = MAX_OBJ_LEVEL;
    }
  i = t_level[level];
  if (i < 1)
    {
      i = 1;
    }
  j = randint (i);
  if (j > MAX_DUN_OBJ)
    {
      j = MAX_DUN_OBJ;
    }
  return j;
}

void
place_object (int y, int x)
{
  int cur_pos, obj;

  if (!in_bounds (y, x) || cave[y][x].tptr != 0)
    {
      return;
    }
  popt (&cur_pos);
  cave[y][x].tptr = (worlint)cur_pos;
  obj = get_obj_num (dun_level);
  t_list[cur_pos] = object_list[obj];
  magic_treasure (cur_pos, dun_level);
}

void
place_gold (int y, int x)
{
  int cur_pos, i;

  if (!in_bounds (y, x) || cave[y][x].tptr != 0)
    {
      return;
    }
  popt (&cur_pos);
  cave[y][x].tptr = (worlint)cur_pos;
  if (randint (20) == 1)
    {
      i = randint (MAX_GOLD);
    }
  else
    {
      i = (int)((float)(randint (dun_level + 3) + 2) / 3.0f);
    }
  if (i < 1)
    {
      i = 1;
    }
  if (i > MAX_GOLD)
    {
      i = MAX_GOLD;
    }
  t_list[cur_pos] = gold_list[i];
  t_list[cur_pos].cost
      = t_list[cur_pos].cost
        + randint (t_list[cur_pos].cost > 0 ? (9 * t_list[cur_pos].cost) : 1);
}

void
place_trap (int y, int x, int typ, int subval)
{
  int cur_pos;

  if (!in_bounds (y, x) || cave[y][x].tptr != 0)
    {
      return;
    }
  popt (&cur_pos);
  cave[y][x].tptr = (worlint)cur_pos;
  if (typ == 1)
    {
      if (subval < 1 || subval > MAX_TRAPA)
        {
          subval = randint (MAX_TRAPA);
        }
      t_list[cur_pos] = trap_lista[subval];
    }
  else
    {
      if (subval < 1 || subval > MAX_TRAPB)
        {
          subval = randint (MAX_TRAPB);
        }
      t_list[cur_pos] = trap_listb[subval];
    }
}

void
alloc_object (obj_set alloc_set, int typ, int num)
{
  int i, y, x, tries;

  for (i = 0; i < num; i++)
    {
      for (tries = 0; tries < 200; tries++)
        {
          y = randint (cur_height - 2) + 1;
          x = randint (cur_width - 2) + 1;
          if (SET_IN (alloc_set, cave[y][x].fval) && cave[y][x].fopen
              && cave[y][x].tptr == 0)
            {
              if (typ == 1)
                {
                  place_trap (y, x, 1, randint (MAX_TRAPA));
                }
              else if (typ == 2)
                {
                  place_trap (y, x, 2, randint (MAX_TRAPB));
                }
              else if (typ == 3)
                {
                  int p;
                  popt (&p);
                  cave[y][x].tptr = (worlint)p;
                  t_list[p] = rubble;
                  cave[y][x].fopen = FALSE;
                }
              else if (typ == 4)
                {
                  place_gold (y, x);
                }
              else
                {
                  place_object (y, x);
                }
              break;
            }
        }
    }
}

void
summon_object (int y, int x, int num, int typ)
{
  /* Exact moria.obj proc_1fed1: 5x5 drop scatter, up to 19 tries,
   * typ 1=object, 2=gold, 3=50/50 object or gold */
  int i, k, ty, tx;

  for (i = 0; i < num; i++)
    {
      for (k = 0; k <= 18; k++)
        {
          ty = y - 3 + randint (5);
          tx = x - 3 + randint (5);
          if (in_bounds (ty, tx) && SET_IN (floor_set, cave[ty][tx].fval)
              && cave[ty][tx].tptr == 0)
            {
              if (typ == 1)
                {
                  place_object (ty, tx);
                }
              else if (typ == 2)
                {
                  place_gold (ty, tx);
                }
              else if (typ == 3)
                {
                  if (randint (100) < 50)
                    {
                      place_object (ty, tx);
                    }
                  else
                    {
                      place_gold (ty, tx);
                    }
                }
              lite_spot (ty, tx);
              break;
            }
        }
    }
}

void
random_object (int y, int x, int num)
{
  int i, j, k, ty, tx;

  for (i = 0; i < num; i++)
    {
      for (k = 0; k < 10; k++)
        {
          ty = y - 2 + randint (3);
          tx = x - 2 + randint (3);
          if (in_bounds (ty, tx) && cave[ty][tx].fopen
              && cave[ty][tx].tptr == 0)
            {
              j = randint (100);
              if (j < 60)
                {
                  place_object (ty, tx);
                }
              else
                {
                  place_gold (ty, tx);
                }
              lite_spot (ty, tx);
              break;
            }
        }
    }
}

boolean
panel_contains (int y, int x)
{
  return (y >= panel_row_min && y <= panel_row_max && x >= panel_col_min
          && x <= panel_col_max)
             ? TRUE
             : FALSE;
}

boolean
get_panel (int y, int x)
{
  int prow, pcol;

  prow = panel_row;
  pcol = panel_col;
  if (y < panel_row_min + 2 || y > panel_row_max - 2)
    {
      prow = (y - 2) / (SCREEN_HEIGHT / 2);
      if (prow > max_panel_rows)
        {
          prow = max_panel_rows;
        }
      if (prow < 0)
        {
          prow = 0;
        }
    }
  if (x < panel_col_min + 3 || x > panel_col_max - 3)
    {
      pcol = (x - 3) / (SCREEN_WIDTH / 2);
      if (pcol > max_panel_cols)
        {
          pcol = max_panel_cols;
        }
      if (pcol < 0)
        {
          pcol = 0;
        }
    }
  if (prow != panel_row || pcol != panel_col || panel_row_max == 0)
    {
      panel_row = prow;
      panel_col = pcol;
      panel_row_min = panel_row * (SCREEN_HEIGHT / 2) + 1;
      panel_row_max = panel_row_min + SCREEN_HEIGHT - 1;
      if (panel_row_max > cur_height)
        {
          panel_row_max = cur_height;
          panel_row_min = cur_height - SCREEN_HEIGHT + 1;
          if (panel_row_min < 1)
            {
              panel_row_min = 1;
            }
        }
      panel_col_min = panel_col * (SCREEN_WIDTH / 2) + 1;
      panel_col_max = panel_col_min + SCREEN_WIDTH - 1;
      if (panel_col_max > cur_width)
        {
          panel_col_max = cur_width;
          panel_col_min = cur_width - SCREEN_WIDTH + 1;
          if (panel_col_min < 1)
            {
              panel_col_min = 1;
            }
        }
      return TRUE;
    }
  return FALSE;
}

char
loc_symbol (int y, int x)
{
  cave_type *c;
  char sym;

  if (y < 1 || y > cur_height || x < 1 || x > cur_width)
    {
      return ' ';
    }
  if (y == char_row && x == char_col && !find_flag)
    {
      return '@';
    }
  if (py.flags.blind > 0)
    {
      return ' ';
    }
  c = &cave[y][x];
  if (c->cptr > 0 && c->cptr <= MAX_MALLOC && m_list[c->cptr].ml)
    {
      int mp = m_list[c->cptr].mptr;
      if ((c_list[mp].cmove & 0x00010000UL) == 0UL || py.flags.see_inv)
        {
          return c_list[mp].cchar;
        }
    }
  if (!c->pl && !c->tl)
    {
      if (c->fm && c->tptr > 0 && t_list[c->tptr].tval != 101)
        {
          sym = t_list[c->tptr].tchar;
        }
      else
        {
          return ' ';
        }
    }
  else if (c->tptr > 0 && c->tptr <= MAX_TALLOC)
    {
      /* 101 = unseen trap, 109 = secret door */
      if (t_list[c->tptr].tval == 101)
        {
          sym = c->fchar;
        }
      else if (t_list[c->tptr].tval == 109)
        {
          sym = '#';
        }
      else
        {
          sym = t_list[c->tptr].tchar;
        }
    }
  else
    {
      sym = c->fchar;
    }
  if (py.flags.image > 0 && c->fm && randint (12) == 1)
    {
      sym = (char)(randint (95) + 31);
    }
  return sym;
}

void
lite_spot (int y, int x)
{
  if (panel_contains (y, x))
    {
      print_ch (loc_symbol (y, x), y, x);
    }
}

void
move_cursor (int y, int x)
{
  int r, c;

  r = y - panel_row_min + 1;
  c = x - panel_col_min + 13;
  if (r >= 1 && r <= 22 && c >= 13 && c <= 78)
    {
      move (r, c);
      refresh ();
    }
}

void
prt_map (void)
{
  int y, x;
  char line[SCREEN_WIDTH + 4];
  int len;

  for (y = panel_row_min; y <= panel_row_max; y++)
    {
      len = 0;
      for (x = panel_col_min; x <= panel_col_max && len < SCREEN_WIDTH; x++)
        {
          line[len++] = loc_symbol (y, x);
        }
      line[len] = '\0';
      put_buffer (line, y - panel_row_min + 2, 14);
    }
  move_cursor (char_row, char_col);
}

void
draw_cave (void)
{
  clear_screen (1, 1);
  prt_stat_block ();
  prt_map ();
}

void
light_room (int y, int x)
{
  int i, j, y1, y2, x1, x2;

  /* Match original Moria 1.10 11x33 room-grid light_room / find_light */
  y1 = ((y - 1) / 11) * 11 + 1;
  x1 = ((x - 1) / 33) * 33 + 1;
  y2 = y1 + 10;
  x2 = x1 + 32;
  if (y1 < 1)
    {
      y1 = 1;
    }
  if (y2 > cur_height)
    {
      y2 = cur_height;
    }
  if (x1 < 1)
    {
      x1 = 1;
    }
  if (x2 > cur_width)
    {
      x2 = cur_width;
    }

  for (i = y1; i <= y2; i++)
    {
      for (j = x1; j <= x2; j++)
        {
          if (cave[i][j].fval == lopen_floor.ftval)
            {
              int dy, dx;
              for (dy = i - 1; dy <= i + 1; dy++)
                {
                  for (dx = j - 1; dx <= j + 1; dx++)
                    {
                      if (dy >= 1 && dy <= cur_height && dx >= 1
                          && dx <= cur_width)
                        {
                          cave[dy][dx].pl = TRUE;
                          if (cave[dy][dx].tptr > 0)
                            {
                              cave[dy][dx].fm = TRUE;
                            }
                          lite_spot (dy, dx);
                        }
                    }
                }
            }
        }
    }
}

void
move_light (int y1, int x1, int y2, int x2)
{
  int i, j;

  /* Match original Moria 1.10 sub1_move_light: innate 1-square radius around
   * '@' */
  for (i = y1 - 1; i <= y1 + 1; i++)
    {
      for (j = x1 - 1; j <= x1 + 1; j++)
        {
          if (i >= 1 && i <= cur_height && j >= 1 && j <= cur_width)
            {
              cave[i][j].tl = FALSE;
              lite_spot (i, j);
            }
        }
    }
  if (py.flags.blind < 1)
    {
      for (i = y2 - 1; i <= y2 + 1; i++)
        {
          for (j = x2 - 1; j <= x2 + 1; j++)
            {
              if (i >= 1 && i <= cur_height && j >= 1 && j <= cur_width)
                {
                  cave[i][j].tl = TRUE;
                  /* Permanent memory of walls, corridors, doors, and stairs */
                  if (!cave[i][j].fopen || cave[i][j].fval == corr_floor1.ftval
                      || cave[i][j].fval == corr_floor2.ftval
                      || cave[i][j].fval == corr_floor3.ftval)
                    {
                      cave[i][j].pl = TRUE;
                    }
                  if (cave[i][j].tptr > 0)
                    {
                      cave[i][j].fm = TRUE;
                    }
                  lite_spot (i, j);
                }
            }
        }
      if (cave[y2][x2].fval == lopen_floor.ftval)
        {
          light_room (y2, x2);
        }
    }
  else
    {
      lite_spot (y2, x2);
    }
}

void
check_view (void)
{
  int i;

  for (i = muptr; i != 0; i = m_list[i].nptr)
    {
      update_mon (i);
    }
}

int
cnv_stat (int stat_val, char *out_str)
{
  if (stat_val > 18)
    {
      int part2 = stat_val - 18;
      if (part2 >= 100)
        {
          part2 = 100;
        }
      sprintf (out_str, "18/%02d", part2);
    }
  else
    {
      sprintf (out_str, "%6d", stat_val);
    }
  return stat_val;
}

static int
in_statp (int stat)
{
  if (stat < 18)
    {
      stat++;
    }
  else if (stat < 88)
    {
      stat += randint (25);
    }
  else if (stat < 108)
    {
      stat += randint (10);
    }
  else
    {
      stat++;
    }
  if (stat > 118)
    {
      stat = 118;
    }
  return stat;
}

int
de_statp (int stat)
{
  if (stat < 19)
    {
      stat--;
    }
  else if (stat < 71)
    {
      stat -= randint (30);
      if (stat < 18)
        {
          stat = 18;
        }
    }
  else if (stat < 109)
    {
      stat -= randint (12);
    }
  else
    {
      stat -= randint (4);
    }
  if (stat < 3)
    {
      stat = 3;
    }
  return stat;
}

int
adjust_stat (int stat_val, int adj)
{
  int i;

  if (adj > 0)
    {
      for (i = 0; i < adj; i++)
        {
          if (stat_val < 18)
            {
              stat_val++;
            }
          else
            {
              stat_val += 10;
              if (stat_val > 118)
                {
                  stat_val = 118;
                }
            }
        }
    }
  else if (adj < 0)
    {
      for (i = 0; i < -adj; i++)
        {
          if (stat_val > 27)
            {
              stat_val -= 10;
            }
          else if (stat_val > 18)
            {
              stat_val = 18;
            }
          else if (stat_val > 3)
            {
              stat_val--;
            }
        }
    }
  return stat_val;
}

int
str_adj (void)
{
  int s = py.stat.cstr;
  if (s < 4)
    return -2;
  if (s < 5)
    return -1;
  if (s < 16)
    return 0;
  if (s < 18)
    return 1;
  if (s < 19)
    return 2;
  if (s < 94)
    return 3;
  if (s < 109)
    return 4;
  if (s < 117)
    return 5;
  return 6;
}

int
int_adj (void)
{
  /* Exact moria.obj proc_0a968 */
  int s = py.stat.cint;
  if (s > 117)
    return 7;
  if (s > 107)
    return 6;
  if (s > 87)
    return 5;
  if (s > 67)
    return 4;
  if (s > 17)
    return 3;
  if (s > 14)
    return 2;
  if (s > 7)
    return 1;
  return 0;
}

int
wis_adj (void)
{
  /* Exact moria.obj proc_0a8f5 */
  int s = py.stat.cwis;
  if (s > 117)
    return 7;
  if (s > 107)
    return 6;
  if (s > 87)
    return 5;
  if (s > 67)
    return 4;
  if (s > 17)
    return 3;
  if (s > 14)
    return 2;
  if (s > 7)
    return 1;
  return 0;
}

int
dex_adj (void)
{
  int s = py.stat.cdex;
  if (s < 4)
    return -3;
  if (s < 6)
    return -2;
  if (s < 8)
    return -1;
  if (s < 16)
    return 0;
  if (s < 19)
    return 1;
  if (s < 69)
    return 2;
  if (s < 118)
    return 3;
  return 4;
}

int
con_adj (void)
{
  /* Exact moria.obj proc_0a9db */
  int s = py.stat.ccon;
  if (s == 3)
    return -4;
  if (s == 4)
    return -3;
  if (s == 5)
    return -2;
  if (s == 6)
    return -1;
  if (s < 15)
    return 0;
  if (s == 15)
    return 1;
  if (s == 16)
    return 2;
  if (s == 17)
    return 3;
  if (s < 94)
    return 4;
  if (s < 117)
    return 5;
  return 6;
}

int
chr_adj (void)
{
  int s = py.stat.cchr;
  if (s <= 3)
    return -3;
  if (s <= 5)
    return -2;
  if (s <= 7)
    return -1;
  if (s <= 15)
    return 0;
  if (s <= 17)
    return 1;
  if (s == 18)
    return 2;
  return 3;
}

int
tohit_adj (void)
{
  /* Exact moria.obj proc_0b3e3 */
  int d = py.stat.cdex;
  int s = py.stat.cstr;
  int total;

  if (d < 4)
    total = -3;
  else if (d < 6)
    total = -2;
  else if (d < 8)
    total = -1;
  else if (d < 16)
    total = 0;
  else if (d < 19)
    total = 1;
  else if (d < 69)
    total = 2;
  else if (d < 118)
    total = 3;
  else
    total = 4;

  if (s < 4)
    total -= 2;
  else if (s < 5)
    total -= 1;
  else if (s < 18)
    total += 0;
  else if (s < 69)
    total += 1;
  else if (s < 94)
    total += 2;
  else if (s < 109)
    total += 3;
  else if (s < 117)
    total += 4;
  else
    total += 5;

  return total;
}

int
todam_adj (void)
{
  /* Exact moria.obj proc_0b56a */
  return str_adj ();
}

int
toac_adj (void)
{
  /* Exact moria.obj proc_0b4c3 */
  int d = py.stat.cdex;
  if (d < 4)
    return -4;
  if (d == 4)
    return -3;
  if (d == 5)
    return -2;
  if (d == 6)
    return -1;
  if (d < 13)
    return 0;
  if (d < 15)
    return 1;
  if (d < 16)
    return 2;
  if (d < 18)
    return 3;
  if (d < 59)
    return 4;
  if (d < 94)
    return 5;
  if (d < 117)
    return 6;
  return 7;
}

int
todis_adj (void)
{
  return dex_adj () * 2;
}
int
mhp_adj (void)
{
  return con_adj ();
}

void
prt_stat (const char *stat_name, int stat_val, int row)
{
  stat_type sbuf;
  vtype out_val;

  cnv_stat (stat_val, sbuf);
  sprintf (out_val, "%-6s%s", stat_name, sbuf);
  put_buffer (out_val, row, stat_column);
}

void
prt_title (void)
{
  vtype buf;
  sprintf (buf, "%-12.12s", py.misc.title);
  put_buffer (buf, 5, stat_column);
}

void
prt_level (void)
{
  vtype buf;
  sprintf (buf, "LEV : %-6d", py.misc.lev);
  put_buffer (buf, 14, stat_column);
}

void
prt_experience (void)
{
  vtype buf;
  sprintf (buf, "EXP : %-6d", py.misc.exp);
  put_buffer (buf, 15, stat_column);
}

void
prt_mana (void)
{
  vtype buf;
  sprintf (buf, "MANA: %-6d", (int)py.misc.cmana);
  put_buffer (buf, 16, stat_column);
}

void
prt_hp (void)
{
  vtype buf;
  sprintf (buf, "MHP : %-6d", py.misc.mhp);
  put_buffer (buf, 17, stat_column);
  sprintf (buf, "CHP : %-6d", (int)py.misc.chp);
  put_buffer (buf, 18, stat_column);
}

void
prt_ac (void)
{
  vtype buf;
  sprintf (buf, "AC  : %-6d", py.misc.pac + py.misc.ptoac);
  put_buffer (buf, 20, stat_column);
}

void
prt_gold (void)
{
  vtype buf;
  sprintf (buf, "GOLD: %-6d", py.misc.au);
  put_buffer (buf, 21, stat_column);
}

void
prt_depth (void)
{
  vtype buf;
  int depths = dun_level * 50;

  if (depths == 0)
    {
      strcpy (buf, "Town level");
    }
  else
    {
      sprintf (buf, "Depth: %d (feet)", depths);
    }
  prt (buf, 24, 61);
}

void
prt_hunger (void)
{
  if (py.flags.food < PLAYER_FOOD_WEAK)
    {
      put_buffer ("Weak    ", 24, 1);
    }
  else if (py.flags.food < PLAYER_FOOD_ALERT)
    {
      put_buffer ("Hungry  ", 24, 1);
    }
  else
    {
      put_buffer ("        ", 24, 1);
    }
}

void
prt_blind (void)
{
  put_buffer (py.flags.blind > 0 ? "Blind  " : "       ", 24, 9);
}

void
prt_confused (void)
{
  put_buffer (py.flags.confused > 0 ? "Confused  " : "          ", 24, 16);
}

void
prt_afraid (void)
{
  put_buffer (py.flags.afraid > 0 ? "Afraid  " : "        ", 24, 26);
}

void
prt_poisoned (void)
{
  put_buffer (py.flags.poisoned > 0 ? "Poisoned  " : "          ", 24, 34);
}

void
prt_state (void)
{
  if (py.flags.search_flag)
    {
      put_buffer ("Searching  ", 24, 44);
    }
  else if (py.flags.rest > 0)
    {
      put_buffer ("Resting    ", 24, 44);
    }
  else
    {
      put_buffer ("           ", 24, 44);
    }
}

void
prt_speed (void)
{
  /* Moria 1.10 status line has no separate speed label */
}

void
prt_study (void)
{
}

void
prt_stat_block (void)
{
  vtype buf;

  sprintf (buf, "%-12.12s", py.misc.race);
  put_buffer (buf, 3, stat_column);
  sprintf (buf, "%-12.12s", py.misc.tclass);
  put_buffer (buf, 4, stat_column);
  prt_title ();
  prt_stat ("STR : ", py.stat.cstr, 7);
  prt_stat ("INT : ", py.stat.cint, 8);
  prt_stat ("WIS : ", py.stat.cwis, 9);
  prt_stat ("DEX : ", py.stat.cdex, 10);
  prt_stat ("CON : ", py.stat.ccon, 11);
  prt_stat ("CHR : ", py.stat.cchr, 12);
  prt_level ();
  prt_experience ();
  prt_mana ();
  prt_hp ();
  prt_ac ();
  prt_gold ();
  prt_hunger ();
  prt_blind ();
  prt_confused ();
  prt_afraid ();
  prt_poisoned ();
  prt_state ();
  prt_depth ();
}

void
calc_hitpoints (void)
{
  int gain;

  gain = randint (py.misc.hitdie > 0 ? py.misc.hitdie : 8) + mhp_adj ();
  py.misc.mhp += gain;
  py.misc.chp += (float)gain;
  if ((int)py.misc.chp > py.misc.mhp)
    {
      py.misc.chp = (float)py.misc.mhp;
    }
  prt_hp ();
}

void
calc_mana (int stat_val)
{
  /* Exact moria.obj proc_0cff8: odd/even level mana gain when at least 1 spell
   * learned */
  static const int odd_gain[8] = { 0, 1, 1, 1, 2, 2, 3, 4 };
  static const int even_gain[8] = { 0, 1, 1, 2, 2, 3, 3, 4 };
  int i, gain;
  boolean has_spell = FALSE;

  if (!class_list[py.misc.pclass].mspell && !class_list[py.misc.pclass].pspell)
    {
      py.misc.mana = 0;
      py.misc.cmana = 0.0f;
      return;
    }
  for (i = 1; i <= MAX_SPELLS; i++)
    {
      if (magic_spell[py.misc.pclass][i].learned)
        {
          has_spell = TRUE;
          break;
        }
    }
  if (!has_spell)
    {
      return;
    }
  if (stat_val < 0)
    stat_val = 0;
  if (stat_val > 7)
    stat_val = 7;
  gain = ((py.misc.lev & 1) != 0) ? odd_gain[stat_val] : even_gain[stat_val];
  py.misc.mana += gain;
  py.misc.cmana += (float)gain;
  if (py.misc.mana < 1)
    {
      py.misc.mana = 1;
      py.misc.cmana = 1.0f;
    }
  if (py.misc.cmana > (float)py.misc.mana)
    {
      py.misc.cmana = (float)py.misc.mana;
    }
  prt_mana ();
}

void
gain_level (void)
{
  /* Exact moria.obj proc_0d0c4: level up, hitdie, learn_spell/learn_prayer,
   * calc_mana */
  int req;
  vtype msg;
  boolean redr;

  if (py.misc.exp > 9999999)
    {
      py.misc.exp = 9999999;
    }
  while (py.misc.lev < MAX_PLAYER_LEVEL)
    {
      req = (int)((double)player_title[py.misc.pclass][py.misc.lev].exp
                  * (double)py.misc.expfact);
      if (req <= 0)
        {
          req = py.misc.lev * 20;
        }
      if (py.misc.exp < req)
        {
          break;
        }
      py.misc.lev++;
      strcpy (py.misc.title, player_title[py.misc.pclass][py.misc.lev].title);
      calc_hitpoints ();
      sprintf (msg, "Welcome to level %d.", py.misc.lev);
      msg_print (msg);
      prt_level ();
      prt_title ();
      if (class_list[py.misc.pclass].mspell)
        {
          redr = FALSE;
          learn_spell (&redr);
          if (redr)
            {
              draw_cave ();
            }
          calc_mana (int_adj ());
        }
      else if (class_list[py.misc.pclass].pspell)
        {
          learn_prayer ();
          calc_mana (wis_adj ());
        }
    }
  prt_experience ();
}

void
lose_exp (int amount)
{
  /* Exact moria.obj proc_26178: lose exp, drop levels, reduce mhp, forget
   * highest learned spell/prayer */
  int i, loss, hp_loss, sp;

  py.misc.exp -= amount;
  if (py.misc.exp < 0)
    {
      py.misc.exp = 0;
    }
  i = 1;
  while (i < MAX_PLAYER_LEVEL
         && (int)((double)player_title[py.misc.pclass][i].exp
                  * (double)py.misc.expfact)
                <= py.misc.exp)
    {
      i++;
    }
  loss = py.misc.lev - i;
  while (loss > 0 && py.misc.lev > 1)
    {
      int avg = py.misc.mhp / py.misc.lev;
      int roll_max = avg * 2 - 1;
      if (roll_max < 1)
        {
          roll_max = 1;
        }
      py.misc.lev--;
      loss--;
      hp_loss = randint (roll_max);
      py.misc.mhp -= hp_loss;
      if (py.misc.mhp < 1)
        {
          py.misc.mhp = 1;
        }
      if (class_list[py.misc.pclass].mspell
          || class_list[py.misc.pclass].pspell)
        {
          for (sp = 31; sp >= 1; sp--)
            {
              if (magic_spell[py.misc.pclass][sp].learned)
                {
                  magic_spell[py.misc.pclass][sp].learned = FALSE;
                  if (class_list[py.misc.pclass].mspell)
                    {
                      msg_print ("You have forgotten a magic spell!");
                    }
                  else
                    {
                      msg_print ("You have forgotten a prayer!");
                    }
                  break;
                }
            }
        }
    }
  if (py.misc.chp > (float)py.misc.mhp)
    {
      py.misc.chp = (float)py.misc.mhp;
    }
  strcpy (py.misc.title, player_title[py.misc.pclass][py.misc.lev].title);
  prt_experience ();
  prt_hp ();
  prt_level ();
  prt_title ();
}

void
gain_ident_exp (const treasure_type *item)
{
  /* Exact moria.obj: round(item.level / py.misc.lev) XP when item has flags */
  if (item != NULL && (item->flags & 0x7FFFFFFFUL) != 0UL)
    {
      int xp = (int)(((double)item->level
                      / (double)(py.misc.lev > 0 ? py.misc.lev : 1))
                     + 0.5);
      py.misc.exp += xp;
      gain_level ();
    }
}

void
change_speed (int num)
{
  /* Exact moria.obj proc_1c88c: update py.flags.speed and all monster cspeeds
   */
  int i;

  py.flags.speed += num;
  for (i = muptr; i != 0; i = m_list[i].nptr)
    {
      m_list[i].cspeed = (worlint)(m_list[i].cspeed + num);
    }
}

void
add_food (int num)
{
  /* Exact moria.obj proc_21fe1 */
  if (py.flags.food < 0)
    {
      py.flags.food = 0;
    }
  py.flags.food += num;
  if (py.flags.food > 5000)
    {
      msg_print ("You are full.");
    }
  if (py.flags.food > 7500)
    {
      msg_print ("You're getting fat from eating so much.");
      py.flags.food = 7500;
    }
}

boolean
hp_player (int num, const char *kind)
{
  /* Exact moria.obj proc_2553a */
  if (num < 0)
    {
      take_hit (num, kind);
      if (py.misc.chp < 0.0f)
        {
          msg_print ("You feel your life slipping away!");
        }
      return TRUE;
    }
  if (py.misc.chp < (float)py.misc.mhp)
    {
      py.misc.chp += (float)num;
      if (py.misc.chp > (float)py.misc.mhp)
        {
          py.misc.chp = (float)py.misc.mhp;
        }
      prt_hp ();
      if (num < 5)
        {
          msg_print ("You feel a little better.");
        }
      else if (num < 15)
        {
          msg_print ("You feel better.");
        }
      else if (num < 35)
        {
          msg_print ("You feel much better.");
        }
      else
        {
          msg_print ("You feel very good.");
        }
      return TRUE;
    }
  return FALSE;
}

boolean
cure_blindness (void)
{
  if (py.flags.blind > 0)
    {
      py.flags.blind = 0;
      prt_blind ();
      msg_print ("The veil of darkness lifts.");
      move_light (char_row, char_col, char_row, char_col);
      return TRUE;
    }
  return FALSE;
}

boolean
cure_poison (void)
{
  if (py.flags.poisoned > 0)
    {
      py.flags.poisoned = 0;
      prt_poisoned ();
      msg_print ("You feel much better.");
      return TRUE;
    }
  return FALSE;
}

boolean
cure_confusion (void)
{
  if (py.flags.confused > 0)
    {
      py.flags.confused = 0;
      prt_confused ();
      msg_print ("You feel less confused now.");
      return TRUE;
    }
  return FALSE;
}

int
weight_limit (void)
{
  /* Exact moria.obj proc_0c794: cstr * 6 + 50, capped at 220 lbs */
  int w;

  w = py.stat.cstr * 6 + 50;
  if (w > 220)
    {
      w = 220;
    }
  return w;
}

boolean
inven_check_weight (const treasure_type *item)
{
  int w;

  if (item->subval < 256 || item->subval >= 512)
    {
      w = item->weight;
    }
  else
    {
      w = item->weight * (item->number > 0 ? item->number : 1);
    }
  return (inven_weight + w <= weight_limit ()) ? TRUE : FALSE;
}

int
inven_carry (const treasure_type *item)
{
  /* Exact moria.obj proc_0c794: subval >= 256 stacks; subval >= 512 is ammo
   * bundle; total individual items (inven_tot) capped at 22 */
  int i, j, w, cnt, tot, add_tot;

  cnt = (item->subval < 256) ? 1 : (item->number > 0 ? item->number : 1);
  w = (item->subval < 256 || item->subval >= 512) ? item->weight
                                                  : (item->weight * cnt);
  add_tot = (item->subval >= 256 && item->subval < 512) ? cnt : 1;
  tot = 0;
  for (i = 1; i <= inven_ctr; i++)
    {
      tot += (inventory[i].subval >= 256 && inventory[i].subval < 512)
                 ? inventory[i].number
                 : 1;
    }
  if (tot + add_tot > 22)
    {
      return 0;
    }

  if (item->tval != 0 && item->subval >= 256)
    {
      for (i = 1; i <= inven_ctr; i++)
        {
          if (inventory[i].tval == item->tval
              && inventory[i].subval == item->subval)
            {
              inventory[i].number += cnt;
              if (item->subval < 512)
                {
                  inven_weight += w;
                }
              return i;
            }
        }
    }
  if (inven_ctr >= 22)
    {
      return 0;
    }
  /* Insert sorted by descending tval */
  i = 1;
  while (i <= inven_ctr && inventory[i].tval >= item->tval)
    {
      i++;
    }
  for (j = inven_ctr; j >= i; j--)
    {
      inventory[j + 1] = inventory[j];
    }
  inventory[i] = *item;
  inventory[i].number = cnt;
  inven_ctr++;
  inven_weight += w;
  return i;
}

void
inven_destroy (int item_val)
{
  int i;

  if (item_val < 1 || item_val > inven_ctr)
    {
      return;
    }
  if (inventory[item_val].number > 1 && inventory[item_val].subval < 512)
    {
      inventory[item_val].number--;
      inven_weight -= inventory[item_val].weight;
      return;
    }
  inven_weight -= inventory[item_val].weight;
  if (inven_weight < 0)
    {
      inven_weight = 0;
    }
  for (i = item_val; i < inven_ctr; i++)
    {
      inventory[i] = inventory[i + 1];
    }
  inventory[inven_ctr] = blank_treasure;
  inven_ctr--;
}

void
inven_drop (int item_val, int y, int x)
{
  int ptr;

  if (item_val < 1 || item_val > inven_ctr)
    {
      return;
    }
  if (cave[y][x].tptr != 0)
    {
      pusht (cave[y][x].tptr);
    }
  popt (&ptr);
  t_list[ptr] = inventory[item_val];
  t_list[ptr].number = 1;
  cave[y][x].tptr = (worlint)ptr;
  inven_destroy (item_val);
  lite_spot (y, x);
}

void
show_inven (int r1, int r2)
{
  int i, row;
  vtype desc, line;

  row = 2;
  for (i = r1; i <= r2 && i <= inven_ctr && row <= 23; i++)
    {
      objdes_item (desc, &inventory[i], TRUE);
      sprintf (line, "%c) %-68.68s", (char)('a' + i - 1), desc);
      prt (line, row, 1);
      used_line[row] = TRUE;
      row++;
    }
}

void
show_equip (int r1)
{
  static const char *slot_names[10]
      = { ") You are wielding   : ", ") Worn on head       : ",
          ") Worn around neck   : ", ") Worn on body       : ",
          ") Worn on shield arm : ", ") Worn on hands      : ",
          ") Right ring finger  : ", ") Left  ring finger  : ",
          ") Worn on feet       : ", ") Worn about body    : " };
  int i, count;
  vtype desc, line;

  (void)r1;
  count = 0;
  for (i = 0; i < 10; i++)
    {
      int slot = EQUIP_WIELD + i;
      if (inventory[slot].tval > 0)
        {
          count++;
          objdes_item (desc, &inventory[slot], TRUE);
          sprintf (line, "%c%s%.50s", (char)('a' + count - 1), slot_names[i],
                   desc);
          put_buffer (line, count + 2, 1);
          used_line[count + 2] = TRUE;
        }
    }
  if (count == 0)
    {
      put_buffer ("No equipment being used.", 2, 1);
    }
}

boolean
get_item (int *com_val_out, const char *pmt, boolean *redraw_flag, int i,
          int j)
{
  char ch;
  vtype prompt;

  if (inven_ctr == 0 || i > j || i < 1)
    {
      msg_print ("You are not carrying anything.");
      return FALSE;
    }
  if (j > inven_ctr)
    {
      j = inven_ctr;
    }
  sprintf (prompt, "(Items %c-%c, *=inventory, <ESCAPE>=exit) %s",
           (char)('a' + i - 1), (char)('a' + j - 1), pmt);
  for (;;)
    {
      if (!get_com (prompt, &ch))
        {
          return FALSE;
        }
      if (ch == '*')
        {
          clear_screen (2, 1);
          show_inven (i, j);
          if (redraw_flag != NULL)
            {
              *redraw_flag = TRUE;
            }
          continue;
        }
      if (ch >= 'a' && ch <= 'z')
        {
          int idx = (ch - 'a') + 1;
          if (idx >= i && idx <= j)
            {
              *com_val_out = idx;
              return TRUE;
            }
        }
      bell ();
    }
}

boolean
move_dir (int dir, int *y, int *x)
{
  static const int dy[10] = { 0, 1, 1, 1, 0, 0, 0, -1, -1, -1 };
  static const int dx[10] = { 0, -1, 0, 1, -1, 0, 1, -1, 0, 1 };
  int ny, nx;

  if (dir < 1 || dir > 9)
    {
      return FALSE;
    }
  ny = *y + dy[dir];
  nx = *x + dx[dir];
  /* Exact moria.obj proc_0d7b0: 1..cur_height, 1..cur_width */
  if (ny < 1 || ny > cur_height || nx < 1 || nx > cur_width)
    {
      return FALSE;
    }
  *y = ny;
  *x = nx;
  return TRUE;
}

boolean
get_dir (const char *prompt, int *dir, int *com_val_out, int *y, int *x)
{
  /* Exact moria.obj proc_1bc1b: only keypad 1-4, 6-9; retries with
   * "(1 2 3 4 6 7 8 9) " + prompt until valid or ESCAPE */
  char ch;
  int d;
  vtype pmt_cur, pmt_retry;

  strncpy (pmt_cur, prompt != NULL ? prompt : "", sizeof (pmt_cur) - 1);
  pmt_cur[sizeof (pmt_cur) - 1] = '\0';
  sprintf (pmt_retry, "(1 2 3 4 6 7 8 9) %.60s", pmt_cur);

  for (;;)
    {
      if (!get_com (pmt_cur, &ch))
        {
          free_turn_flag = TRUE;
          return FALSE;
        }
      d = (int)ch - '0';
      if (d >= 1 && d <= 9 && d != 5)
        {
          if (py.flags.confused > 0)
            {
              d = randint (9);
            }
          *dir = d;
          if (com_val_out != NULL)
            {
              *com_val_out = (int)ch;
            }
          if (y != NULL && x != NULL)
            {
              if (!move_dir (d, y, x))
                {
                  msg_print ("ERROR detected in GET_DIR");
                  free_turn_flag = TRUE;
                  return FALSE;
                }
            }
          return TRUE;
        }
      strcpy (pmt_cur, pmt_retry);
    }
}

void
calc_spells (int stat_val, spl_type spell, int *num)
{
  int i, fail;

  *num = 0;
  for (i = 1; i <= MAX_SPELLS; i++)
    {
      if (magic_spell[py.misc.pclass][i].learned
          && magic_spell[py.misc.pclass][i].slevel <= py.misc.lev)
        {
          (*num)++;
          spell[*num].splnum = i;
          fail = magic_spell[py.misc.pclass][i].sfail
                 + 3 * (magic_spell[py.misc.pclass][i].slevel - py.misc.lev);
          if ((float)magic_spell[py.misc.pclass][i].smana > py.misc.cmana)
            {
              fail += (int)((float)magic_spell[py.misc.pclass][i].smana
                            - py.misc.cmana)
                      * 10;
            }
          if (fail < 1)
            {
              fail = 1;
            }
          if (fail > 95)
            {
              fail = 95;
            }
          (void)stat_val;
          spell[*num].splchn = fail;
        }
    }
}

void
print_spells (spl_type spell, int num, boolean *redraw_flag)
{
  int i, row, sn;
  vtype line;

  clear_screen (1, 1);
  put_buffer ("   Name                          Level  Mana  %Failure", 2, 1);
  row = 3;
  for (i = 1; i <= num && row <= 23; i++)
    {
      sn = spell[i].splnum;
      sprintf (line, "%c) %-30.30s %3d    %3d      %2d", (char)('a' + i - 1),
               magic_spell[py.misc.pclass][sn].sname,
               magic_spell[py.misc.pclass][sn].slevel,
               magic_spell[py.misc.pclass][sn].smana, spell[i].splchn);
      put_buffer (line, row, 1);
      row++;
    }
  if (redraw_flag != NULL)
    {
      *redraw_flag = TRUE;
    }
}

boolean
get_spell (spl_type spell, int num, int *sn, int *sc, const char *prompt,
           boolean *redraw_flag)
{
  char ch;
  vtype buf;

  if (num <= 0)
    {
      return FALSE;
    }
  sprintf (buf, "(Spells a-%c, *=List, <ESCAPE>=exit) %s",
           (char)('a' + num - 1), prompt);
  for (;;)
    {
      if (!get_com (buf, &ch))
        {
          return FALSE;
        }
      if (ch == '*')
        {
          print_spells (spell, num, redraw_flag);
          continue;
        }
      if (ch >= 'a' && ch < (char)('a' + num))
        {
          int idx = (ch - 'a') + 1;
          *sn = spell[idx].splnum;
          *sc = spell[idx].splchn;
          return TRUE;
        }
      bell ();
    }
}

void
learn_spell (boolean *redraw_flag)
{
  /* Exact moria.obj proc_0cd26: learn spells from carried spellbooks (tval=90)
   */
  int i, count, new_spells, sn, sc;
  u32 spell_flag = 0UL;
  spl_type avail;

  switch (int_adj ())
    {
    case 1:
    case 2:
    case 3:
      new_spells = 1;
      break;
    case 4:
    case 5:
      new_spells = randint (2);
      break;
    case 6:
      new_spells = randint (3);
      break;
    case 7:
      new_spells = randint (2) + 1;
      break;
    default:
      new_spells = 0;
      break;
    }
  for (i = 1; i <= inven_ctr; i++)
    {
      if (inventory[i].tval == 90)
        {
          spell_flag |= inventory[i].flags;
        }
    }
  while (new_spells > 0 && spell_flag != 0UL)
    {
      u32 tmp = spell_flag;
      count = 0;
      while (tmp != 0UL)
        {
          int bit = bit_pos (&tmp);
          if (bit >= 1 && bit <= MAX_SPELLS
              && !magic_spell[py.misc.pclass][bit].learned
              && magic_spell[py.misc.pclass][bit].slevel <= py.misc.lev
              && magic_spell[py.misc.pclass][bit].slevel > 0
              && magic_spell[py.misc.pclass][bit].sname[0] != '\0')
            {
              int fail = magic_spell[py.misc.pclass][bit].sfail
                         + 3
                               * (magic_spell[py.misc.pclass][bit].slevel
                                  - py.misc.lev);
              if ((float)magic_spell[py.misc.pclass][bit].smana
                  > py.misc.cmana)
                {
                  fail += (int)((float)magic_spell[py.misc.pclass][bit].smana
                                - py.misc.cmana)
                          * 10;
                }
              if (fail < 1)
                fail = 1;
              if (fail > 95)
                fail = 95;
              count++;
              avail[count].splnum = bit;
              avail[count].splchn = fail;
            }
        }
      if (count == 0)
        {
          break;
        }
      print_spells (avail, count, redraw_flag);
      if (get_spell (avail, count, &sn, &sc, "Learn which spell?",
                     redraw_flag))
        {
          magic_spell[py.misc.pclass][sn].learned = TRUE;
          if (py.misc.mana == 0)
            {
              py.misc.mana = 1;
              py.misc.cmana = 1.0f;
            }
          new_spells--;
        }
      else
        {
          break;
        }
    }
}

void
learn_prayer (void)
{
  /* Exact moria.obj proc_0ced5: learn prayers from carried Holy Books
   * (tval=91) */
  int i, learned_any = 0;
  u32 prayer_flag = 0UL;

  for (i = 1; i <= inven_ctr; i++)
    {
      if (inventory[i].tval == 91)
        {
          prayer_flag |= inventory[i].flags;
        }
    }
  while (prayer_flag != 0UL)
    {
      int bit = bit_pos (&prayer_flag);
      if (bit >= 1 && bit <= MAX_SPELLS
          && !magic_spell[py.misc.pclass][bit].learned
          && magic_spell[py.misc.pclass][bit].slevel <= py.misc.lev
          && magic_spell[py.misc.pclass][bit].slevel > 0
          && magic_spell[py.misc.pclass][bit].sname[0] != '\0')
        {
          if (py.misc.lev == MAX_PLAYER_LEVEL
              || randint (py.stat.cwis)
                     > randint (18) + magic_spell[py.misc.pclass][bit].slevel)
            {
              magic_spell[py.misc.pclass][bit].learned = TRUE;
              learned_any++;
            }
        }
    }
  if (learned_any > 0)
    {
      if (py.misc.mana == 0)
        {
          py.misc.mana = 1;
          py.misc.cmana = 1.0f;
        }
      msg_print ("You learned new prayers!");
    }
}

void
py_bonuses (const treasure_type *tobj, int factor)
{
  /* Exact moria.obj proc_1d039 */
  int i, p1 = tobj->p1 * factor;
  u32 f = tobj->flags;

  if ((f & 0x00000001UL) != 0UL)
    {
      py.stat.cstr = adjust_stat (py.stat.cstr, p1);
      py.stat.str = adjust_stat (py.stat.str, p1);
    }
  if ((f & 0x00000002UL) != 0UL)
    {
      py.stat.cdex = adjust_stat (py.stat.cdex, p1);
      py.stat.dex = adjust_stat (py.stat.dex, p1);
    }
  if ((f & 0x00000004UL) != 0UL)
    {
      py.stat.ccon = adjust_stat (py.stat.ccon, p1);
      py.stat.con = adjust_stat (py.stat.con, p1);
    }
  if ((f & 0x00000008UL) != 0UL)
    {
      py.stat.cint = adjust_stat (py.stat.cint, p1);
      py.stat.intel = adjust_stat (py.stat.intel, p1);
    }
  if ((f & 0x00000010UL) != 0UL)
    {
      py.stat.cwis = adjust_stat (py.stat.cwis, p1);
      py.stat.wis = adjust_stat (py.stat.wis, p1);
    }
  if ((f & 0x00000020UL) != 0UL)
    {
      py.stat.cchr = adjust_stat (py.stat.cchr, p1);
      py.stat.chr = adjust_stat (py.stat.chr, p1);
    }
  if ((f & 0x00000040UL) != 0UL)
    py.misc.srh += p1;
  if ((f & 0x00000100UL) != 0UL)
    py.misc.stl += 2 * factor;
  if ((f & 0x00001000UL) != 0UL)
    change_speed (-p1);
  if ((f & 0x08000000UL) != 0UL && factor > 0)
    py.flags.blind += 100;
  if ((f & 0x10000000UL) != 0UL && factor > 0)
    py.flags.afraid += 50;

  /* Recompute all shared boolean equipment flags from worn slots 23..32 */
  py.flags.slow_digest = FALSE;
  py.flags.aggravate = FALSE;
  py.flags.teleport = FALSE;
  py.flags.regenerate = FALSE;
  py.flags.fire_resist = FALSE;
  py.flags.acid_resist = FALSE;
  py.flags.cold_resist = FALSE;
  py.flags.free_act = FALSE;
  py.flags.see_inv = FALSE;
  py.flags.lght_resist = FALSE;
  py.flags.ffall = FALSE;
  py.flags.sustain_str = FALSE;
  py.flags.sustain_int = FALSE;
  py.flags.sustain_wis = FALSE;
  py.flags.sustain_con = FALSE;
  py.flags.sustain_dex = FALSE;
  py.flags.sustain_chr = FALSE;

  for (i = EQUIP_WIELD; i <= EQUIP_OUTER; i++)
    {
      u32 ef;
      if (inventory[i].tval <= 0)
        continue;
      ef = inventory[i].flags;
      if ((ef & 0x00000080UL) != 0UL)
        py.flags.slow_digest = TRUE;
      if ((ef & 0x00000200UL) != 0UL)
        py.flags.aggravate = TRUE;
      if ((ef & 0x00000400UL) != 0UL)
        py.flags.teleport = TRUE;
      if ((ef & 0x00000800UL) != 0UL)
        py.flags.regenerate = TRUE;
      if ((ef & 0x00080000UL) != 0UL)
        py.flags.fire_resist = TRUE;
      if ((ef & 0x00100000UL) != 0UL)
        py.flags.acid_resist = TRUE;
      if ((ef & 0x00200000UL) != 0UL)
        py.flags.cold_resist = TRUE;
      if ((ef & 0x00400000UL) != 0UL)
        {
          switch (inventory[i].p1)
            {
            case 1:
              py.flags.sustain_str = TRUE;
              break;
            case 2:
              py.flags.sustain_int = TRUE;
              break;
            case 3:
              py.flags.sustain_wis = TRUE;
              break;
            case 4:
              py.flags.sustain_con = TRUE;
              break;
            case 5:
              py.flags.sustain_dex = TRUE;
              break;
            case 6:
              py.flags.sustain_chr = TRUE;
              break;
            default:
              break;
            }
        }
      if ((ef & 0x00800000UL) != 0UL)
        py.flags.free_act = TRUE;
      if ((ef & 0x01000000UL) != 0UL)
        py.flags.see_inv = TRUE;
      if ((ef & 0x02000000UL) != 0UL)
        py.flags.lght_resist = TRUE;
      if ((ef & 0x04000000UL) != 0UL)
        py.flags.ffall = TRUE;
    }
  calc_bonuses ();
}

void
calc_bonuses (void)
{
  int i, ac, toac, tohit, todam;

  ac = 0;
  toac = toac_adj ();
  tohit = tohit_adj ();
  todam = todam_adj ();

  for (i = EQUIP_WIELD; i <= EQUIP_AUX; i++)
    {
      if (inventory[i].tval > 0)
        {
          ac += inventory[i].ac;
          toac += inventory[i].toac;
          if (i != EQUIP_AUX)
            {
              tohit += inventory[i].tohit;
              todam += inventory[i].todam;
            }
        }
    }
  if (py.flags.blessed > 0)
    {
      toac += 2;
      tohit += 5;
    }
  if (py.flags.invuln > 0)
    {
      toac += 100;
    }
  py.misc.pac = ac;
  py.misc.ptoac = toac;
  py.misc.ptohit = tohit;
  py.misc.ptodam = todam;
}

boolean
find_range (int item1, int item2, int *j, int *k)
{
  int i;
  boolean found;

  found = FALSE;
  *j = 0;
  *k = 0;
  for (i = 1; i <= inven_ctr; i++)
    {
      if (inventory[i].tval == item1 || inventory[i].tval == item2)
        {
          if (!found)
            {
              *j = i;
              found = TRUE;
            }
          *k = i;
        }
    }
  return found;
}

void
init_inventory (void)
{
  int i, idx;

  inven_ctr = 0;
  inven_weight = 0;
  equip_ctr = 0;
  for (i = 1; i <= INVEN_MAX + 1; i++)
    {
      inventory[i] = blank_treasure;
    }
  for (i = 1; i <= 12; i++)
    {
      idx = player_init[py.misc.pclass][i];
      if (idx >= 1 && idx <= INVEN_INIT_MAX)
        {
          treasure_type item = inventory_init[idx];
          inven_carry (&item);
        }
    }
  calc_bonuses ();
}

void
likert (int x, int y, char *out_str)
{
  int v;

  if (y <= 0)
    {
      y = 1;
    }
  v = x / y;
  switch (v)
    {
    case 0:
    case 1:
      strcpy (out_str, "Very Poor");
      break;
    case 2:
      strcpy (out_str, "Poor");
      break;
    case 3:
      strcpy (out_str, "Novice");
      break;
    case 4:
      strcpy (out_str, "Fair");
      break;
    case 5:
      strcpy (out_str, "Good");
      break;
    case 6:
      strcpy (out_str, "Very Good");
      break;
    case 7:
    case 8:
      strcpy (out_str, "Excellent");
      break;
    default:
      strcpy (out_str, (v < 0) ? "Very Poor" : "Expert");
      break;
    }
}

void
put_character (void)
{
  vtype buf;

  clear_screen (1, 1);
  sprintf (buf, "Name      : %s", py.misc.name);
  put_buffer (buf, 3, 3);
  sprintf (buf, "Race      : %s", py.misc.race);
  put_buffer (buf, 4, 3);
  sprintf (buf, "Sex       : %s", py.misc.sex);
  put_buffer (buf, 5, 3);
  sprintf (buf, "Class     : %s", py.misc.tclass);
  put_buffer (buf, 6, 3);
}

void
put_stats (void)
{
  vtype buf;
  stat_type sbuf;

  cnv_stat (py.stat.cstr, sbuf);
  sprintf (buf, "STR : %s", sbuf);
  put_buffer (buf, 3, 65);
  cnv_stat (py.stat.cint, sbuf);
  sprintf (buf, "INT : %s", sbuf);
  put_buffer (buf, 4, 65);
  cnv_stat (py.stat.cwis, sbuf);
  sprintf (buf, "WIS : %s", sbuf);
  put_buffer (buf, 5, 65);
  cnv_stat (py.stat.cdex, sbuf);
  sprintf (buf, "DEX : %s", sbuf);
  put_buffer (buf, 6, 65);
  cnv_stat (py.stat.ccon, sbuf);
  sprintf (buf, "CON : %s", sbuf);
  put_buffer (buf, 7, 65);
  cnv_stat (py.stat.cchr, sbuf);
  sprintf (buf, "CHR : %s", sbuf);
  put_buffer (buf, 8, 65);

  sprintf (buf, "+ To Hit   : %d ", py.misc.ptohit);
  put_buffer (buf, 10, 4);
  sprintf (buf, "+ To Damage: %d ", py.misc.ptodam);
  put_buffer (buf, 11, 4);
  sprintf (buf, "+ To AC    : %d ", py.misc.ptoac);
  put_buffer (buf, 12, 4);
  sprintf (buf, "  Total AC : %d ", py.misc.pac + py.misc.ptoac);
  put_buffer (buf, 13, 4);
}

void
put_misc1 (void)
{
  vtype buf;

  sprintf (buf, "Age          : %d ", py.misc.age);
  put_buffer (buf, 3, 40);
  sprintf (buf, "Height       : %d ", py.misc.ht);
  put_buffer (buf, 4, 40);
  sprintf (buf, "Weight       : %d ", py.misc.wt);
  put_buffer (buf, 5, 40);
  sprintf (buf, "Social Class : %d ", py.misc.sc);
  put_buffer (buf, 6, 40);
}

void
put_misc2 (void)
{
  vtype buf;

  sprintf (buf, "Level      : %d ", py.misc.lev);
  put_buffer (buf, 10, 31);
  sprintf (buf, "Experience : %d ", py.misc.exp);
  put_buffer (buf, 11, 31);
  sprintf (buf, "Gold       : %d ", py.misc.au);
  put_buffer (buf, 12, 31);
  sprintf (buf, "Max Hit Points : %d ", py.misc.mhp);
  put_buffer (buf, 10, 54);
  sprintf (buf, "Cur Hit Points : %d ", (int)py.misc.chp);
  put_buffer (buf, 11, 54);
  sprintf (buf, "Max Mana       : %d ", py.misc.mana);
  put_buffer (buf, 12, 54);
  sprintf (buf, "Cur Mana       : %d ", (int)py.misc.cmana);
  put_buffer (buf, 13, 54);
}

void
put_misc3 (void)
{
  vtype buf, rating;
  int xbth, xbthb, xfos, xsrh, xstl, xdis;

  xbth = py.misc.bth + py.misc.lev * 2;
  xbthb = py.misc.bthb + py.misc.lev * 2;
  xfos = 27 - py.misc.fos;
  if (xfos < 0)
    {
      xfos = 0;
    }
  xsrh = py.misc.srh;
  xstl = py.misc.stl;
  xdis = py.misc.disarm + py.misc.lev;

  put_buffer ("(Miscellaneous Abilities)", 16, 13);
  likert (xbth, 12, rating);
  sprintf (buf, "Fighting  : %-12s", rating);
  put_buffer (buf, 17, 4);
  likert (xbthb, 12, rating);
  sprintf (buf, "Bows/Throw: %-12s", rating);
  put_buffer (buf, 18, 4);
  likert (xfos, 3, rating);
  sprintf (buf, "Perception: %-12s", rating);
  put_buffer (buf, 19, 4);
  likert (xsrh, 6, rating);
  sprintf (buf, "Searching : %-12s", rating);
  put_buffer (buf, 17, 30);
  likert (xstl, 1, rating);
  sprintf (buf, "Stealth   : %-12s", rating);
  put_buffer (buf, 18, 30);
  likert (xdis, 8, rating);
  sprintf (buf, "Disarming : %-12s", rating);
  put_buffer (buf, 19, 30);
}

void
display_char (void)
{
  put_character ();
  put_misc1 ();
  put_stats ();
  put_misc2 ();
  put_misc3 ();
}

void
change_trap (int y, int x)
{
  int t = cave[y][x].tptr;

  if (t > 0 && t <= MAX_TALLOC && t_list[t].tval == 101)
    {
      t_list[t].tval = 102;
      cave[y][x].fm = TRUE;
      lite_spot (y, x);
    }
}

void
take_hit (int damage, const char *hit_from)
{
  if (py.flags.rest > 0)
    {
      py.flags.rest = 0;
      prt_state ();
    }
  if (py.flags.search_flag)
    {
      py.flags.search_flag = FALSE;
      change_speed (-1);
      prt_state ();
    }
  find_flag = FALSE;
  if (py.flags.invuln > 0)
    {
      damage = 0;
    }
  py.misc.chp -= (float)damage;
  if (py.misc.chp <= -1.0f)
    {
      if (!wizard1)
        {
          death = TRUE;
          strncpy (died_from, hit_from != NULL ? hit_from : "",
                   sizeof (died_from) - 1);
          died_from[sizeof (died_from) - 1] = '\0';
          moria_flag = TRUE;
        }
      else
        {
          py.misc.chp = (float)py.misc.mhp;
        }
    }
  prt_hp ();
}

void
find_monster_name (int mptr, char *out_name, boolean capital)
{
  if (mptr < 1 || mptr > MAX_CREATURES)
    {
      strcpy (out_name, capital ? "It" : "it");
      return;
    }
  sprintf (out_name, "%s%s", capital ? "The " : "the ", c_list[mptr].name);
}

boolean
player_saves (void)
{
  int sv = py.misc.save + wis_adj () * 2 + py.misc.lev;
  return (randint (100) <= sv) ? TRUE : FALSE;
}

int
movement_rate (int cspeed)
{
  /* Exact moria.obj proc_1cae1: speed<=0 moves every (|speed|+2) turns (0 =>
   * half speed) */
  int div;

  if (cspeed > 0)
    {
      return cspeed;
    }
  div = (cspeed < 0) ? -cspeed : cspeed;
  div += 2;
  return ((turn % div) == 0) ? 1 : 0;
}

boolean
inc_stat (int stat_idx)
{
  switch (stat_idx)
    {
    case 0:
      if (py.stat.str < 118)
        {
          py.stat.str = in_statp (py.stat.str);
          py.stat.cstr = py.stat.str;
          prt_stat ("STR : ", py.stat.cstr, 7);
          calc_bonuses ();
          return TRUE;
        }
      break;
    case 1:
      if (py.stat.intel < 118)
        {
          py.stat.intel = in_statp (py.stat.intel);
          py.stat.cint = py.stat.intel;
          prt_stat ("INT : ", py.stat.cint, 8);
          return TRUE;
        }
      break;
    case 2:
      if (py.stat.wis < 118)
        {
          py.stat.wis = in_statp (py.stat.wis);
          py.stat.cwis = py.stat.wis;
          prt_stat ("WIS : ", py.stat.cwis, 9);
          return TRUE;
        }
      break;
    case 3:
      if (py.stat.dex < 118)
        {
          py.stat.dex = in_statp (py.stat.dex);
          py.stat.cdex = py.stat.dex;
          prt_stat ("DEX : ", py.stat.cdex, 10);
          calc_bonuses ();
          prt_ac ();
          return TRUE;
        }
      break;
    case 4:
      if (py.stat.con < 118)
        {
          py.stat.con = in_statp (py.stat.con);
          py.stat.ccon = py.stat.con;
          prt_stat ("CON : ", py.stat.ccon, 11);
          return TRUE;
        }
      break;
    case 5:
      if (py.stat.chr < 118)
        {
          py.stat.chr = in_statp (py.stat.chr);
          py.stat.cchr = py.stat.chr;
          prt_stat ("CHR : ", py.stat.cchr, 12);
          return TRUE;
        }
      break;
    default:
      break;
    }
  return FALSE;
}

boolean
res_stat (int stat_idx)
{
  switch (stat_idx)
    {
    case 0:
      if (py.stat.cstr < py.stat.str)
        {
          py.stat.cstr = py.stat.str;
          prt_stat ("STR : ", py.stat.cstr, 7);
          calc_bonuses ();
          return TRUE;
        }
      break;
    case 1:
      if (py.stat.cint < py.stat.intel)
        {
          py.stat.cint = py.stat.intel;
          prt_stat ("INT : ", py.stat.cint, 8);
          return TRUE;
        }
      break;
    case 2:
      if (py.stat.cwis < py.stat.wis)
        {
          py.stat.cwis = py.stat.wis;
          prt_stat ("WIS : ", py.stat.cwis, 9);
          return TRUE;
        }
      break;
    case 3:
      if (py.stat.cdex < py.stat.dex)
        {
          py.stat.cdex = py.stat.dex;
          prt_stat ("DEX : ", py.stat.cdex, 10);
          calc_bonuses ();
          prt_ac ();
          return TRUE;
        }
      break;
    case 4:
      if (py.stat.ccon < py.stat.con)
        {
          py.stat.ccon = py.stat.con;
          prt_stat ("CON : ", py.stat.ccon, 11);
          return TRUE;
        }
      break;
    case 5:
      if (py.stat.cchr < py.stat.chr)
        {
          py.stat.cchr = py.stat.chr;
          prt_stat ("CHR : ", py.stat.cchr, 12);
          return TRUE;
        }
      break;
    default:
      break;
    }
  return FALSE;
}

void
lose_str (void)
{
  /* Exact moria.obj proc_25ec0 */
  if (py.flags.sustain_str)
    {
      msg_print ("You feel sick for a moment, then it passes.");
    }
  else
    {
      py.stat.cstr = de_statp (py.stat.cstr);
      prt_stat ("STR : ", py.stat.cstr, 7);
      calc_bonuses ();
      msg_print ("You feel very sick.");
    }
}

void
lose_int (void)
{
  /* Exact moria.obj proc_25f34 */
  if (py.flags.sustain_int)
    {
      msg_print ("You become dizzy for a moment, then it passes.");
    }
  else
    {
      py.stat.cint = de_statp (py.stat.cint);
      prt_stat ("INT : ", py.stat.cint, 8);
      msg_print ("You become very dizzy.");
    }
}

void
lose_wis (void)
{
  /* Exact moria.obj proc_25fa8 */
  if (py.flags.sustain_wis)
    {
      msg_print ("You feel naive for a moment, then it passes.");
    }
  else
    {
      py.stat.cwis = de_statp (py.stat.cwis);
      prt_stat ("WIS : ", py.stat.cwis, 9);
      msg_print ("You feel very naive.");
    }
}

void
lose_dex (void)
{
  /* Exact moria.obj proc_2601c */
  if (py.flags.sustain_dex)
    {
      msg_print ("You feel sore for a moment, then it passes.");
    }
  else
    {
      py.stat.cdex = de_statp (py.stat.cdex);
      prt_stat ("DEX : ", py.stat.cdex, 10);
      calc_bonuses ();
      prt_ac ();
      msg_print ("You feel very sore.");
    }
}

void
lose_con (void)
{
  /* Exact moria.obj proc_26090 */
  if (py.flags.sustain_con)
    {
      msg_print ("You feel sick for a moment, then it passes.");
    }
  else
    {
      py.stat.ccon = de_statp (py.stat.ccon);
      prt_stat ("CON : ", py.stat.ccon, 11);
      msg_print ("You feel very sick.");
    }
}

void
lose_chr (void)
{
  /* Exact moria.obj proc_26104 */
  if (py.flags.sustain_chr)
    {
      msg_print ("Your skin starts to itch, but feels better now.");
    }
  else
    {
      py.stat.cchr = de_statp (py.stat.cchr);
      prt_stat ("CHR : ", py.stat.cchr, 12);
      msg_print ("Your skin starts to itch.");
    }
}

void
summon_monster (int y, int x, boolean slp)
{
  int tries, ty, tx, z, lv;

  lv = dun_level;
  if (lv < 1)
    {
      lv = 1;
    }
  if (lv > MAX_MONS_LEVEL)
    {
      lv = MAX_MONS_LEVEL;
    }
  z = randint (m_level[lv] > 0 ? m_level[lv] : 1);
  for (tries = 0; tries < 19; tries++)
    {
      ty = y + randint (3) - 2;
      tx = x + randint (3) - 2;
      if (in_bounds (ty, tx) && SET_IN (floor_set, cave[ty][tx].fval)
          && cave[ty][tx].cptr == 0 && cave[ty][tx].tptr == 0
          && !(ty == char_row && tx == char_col))
        {
          place_monster (ty, tx, z, slp);
          return;
        }
    }
}

void
summon_undead (int y, int x)
{
  int tries, ty, tx, i, z, max_m;

  max_m = m_level[0] + m_level[MAX_MONS_LEVEL];
  if (max_m < 1 || max_m > MAX_CREATURES)
    {
      max_m = MAX_CREATURES;
    }
  for (tries = 0; tries < 19; tries++)
    {
      ty = y + randint (3) - 2;
      tx = x + randint (3) - 2;
      if (in_bounds (ty, tx) && SET_IN (floor_set, cave[ty][tx].fval)
          && cave[ty][tx].cptr == 0 && cave[ty][tx].tptr == 0
          && !(ty == char_row && tx == char_col))
        {
          z = randint (max_m);
          for (i = 0; i < 20; i++)
            {
              if ((c_list[z].cdefense & 0x00010000UL) != 0UL)
                {
                  place_monster (ty, tx, z, FALSE);
                  return;
                }
              z++;
              if (z > max_m)
                {
                  z = 1;
                }
            }
        }
    }
}

int
attack_blows (int weight, int *wtohit)
{
  /* Exact moria.obj proc_0d5ce */
  int dex_val, ratio, blows;

  *wtohit = 0;
  if (2 * py.stat.cstr < weight)
    {
      *wtohit = -weight;
      return 1;
    }
  if (py.stat.cdex < 10)
    dex_val = 1;
  else if (py.stat.cdex < 19)
    dex_val = 2;
  else if (py.stat.cdex < 68)
    dex_val = 3;
  else if (py.stat.cdex < 108)
    dex_val = 4;
  else if (py.stat.cdex < 118)
    dex_val = 5;
  else
    dex_val = 6;

  ratio = (weight > 0) ? (int)((float)py.stat.cstr / (float)weight) : 10;
  if (ratio < 2)
    blows = 1;
  else if (ratio < 3)
    blows = (int)((float)dex_val / 3.0f);
  else if (ratio < 4)
    blows = (int)((float)dex_val / 2.5f);
  else if (ratio < 5)
    blows = (int)((float)dex_val / 2.0f);
  else if (ratio < 7)
    blows = (int)((float)dex_val / 1.75f);
  else if (ratio < 9)
    blows = (int)((float)dex_val / 1.5f);
  else
    blows = (int)((float)dex_val / 1.25f);

  return blows;
}

static int
inven_damage_count (int typ, int perc)
{
  int i, destroyed = 0;

  /* typ: 1=fire (scrolls/staffs/bows/arrows), 2=cold (potions), 3=acid
   * (armor/scrolls/staffs) */
  for (i = inven_ctr; i >= 1; i--)
    {
      int tv = inventory[i].tval;
      boolean vuln = FALSE;
      if (typ == 1
          && (tv == 70 || tv == 71 || tv == 55 || tv == 12 || tv == 20))
        vuln = TRUE;
      if (typ == 2 && (tv == 75 || tv == 76))
        vuln = TRUE;
      if (typ == 3
          && (tv == 70 || tv == 71 || tv == 55 || tv == 36 || tv == 30
              || tv == 31 || tv == 32))
        vuln = TRUE;
      if (vuln && randint (100) < perc)
        {
          inven_destroy (i);
          destroyed++;
        }
    }
  return destroyed;
}

void
inven_damage (int typ, int perc)
{
  if (inven_damage_count (typ, perc) > 0)
    {
      if (typ == 1)
        {
          msg_print ("There is smoke coming from your pack!");
        }
      else
        {
          msg_print ("There is an acrid smell coming from your pack!");
        }
    }
}

static boolean
minus_ac (void)
{
  /* Exact moria.obj proc_1d55f: Body -> Arm -> Outer -> Hands -> Head */
  static const int slots[5]
      = { EQUIP_BODY, EQUIP_ARM, EQUIP_OUTER, EQUIP_HANDS, EQUIP_HEAD };
  int k, s;

  for (k = 0; k < 5; k++)
    {
      s = slots[k];
      if (inventory[s].tval > 0)
        {
          if (inventory[s].ac + inventory[s].toac <= 0)
            {
              return FALSE;
            }
          inventory[s].toac--;
          calc_bonuses ();
          prt_ac ();
          switch (s)
            {
            case EQUIP_HEAD:
              msg_print ("Your helm is damaged!");
              break;
            case EQUIP_BODY:
              msg_print ("Your armor weakens!");
              break;
            case EQUIP_ARM:
              msg_print ("Your shield weakens!");
              break;
            case EQUIP_HANDS:
              msg_print ("Your gloves are damaged!");
              break;
            case EQUIP_OUTER:
              msg_print ("Your cloak is damaged!");
              break;
            default:
              msg_print ("Unknown armor value in MINUS_AC.");
              break;
            }
          return TRUE;
        }
    }
  return FALSE;
}

void
fire_dam (int dam, const char *kb_str)
{
  /* Exact moria.obj proc_1d7f3: 0.3x on fire_resist, inven_damage(..., 5) */
  if (py.flags.fire_resist)
    {
      dam = (int)((double)dam * 0.3);
    }
  if (py.flags.resist_heat > 0)
    {
      dam = (int)((double)dam * 0.3);
    }
  take_hit (dam, kb_str);
  if (inven_damage_count (1, 5) > 0)
    {
      msg_print ("There is smoke coming from your pack!");
    }
}

void
cold_dam (int dam, const char *kb_str)
{
  /* Exact moria.obj proc_1d8b2: 0.3x on cold_resist */
  if (py.flags.cold_resist)
    {
      dam = (int)((double)dam * 0.3);
    }
  if (py.flags.resist_cold > 0)
    {
      dam = (int)((double)dam * 0.3);
    }
  take_hit (dam, kb_str);
}

void
light_dam (int dam, const char *kb_str)
{
  /* Exact moria.obj proc_1d938: 0.5x on lght_resist */
  if (py.flags.lght_resist)
    {
      dam = (int)((double)dam * 0.5);
    }
  take_hit (dam, kb_str);
}

void
acid_dam (int dam, const char *kb_str)
{
  /* Exact moria.obj proc_1d9ba: 1.0 / 0.75 / 0.5 / 0.25 based on minus_ac +
   * acid_resist */
  int flag = 0;

  if (minus_ac ())
    {
      flag += 1;
    }
  if (py.flags.acid_resist)
    {
      flag += 2;
    }
  switch (flag)
    {
    case 1:
      dam = (int)((double)dam * 0.75);
      break;
    case 2:
      dam = (int)((double)dam * 0.5);
      break;
    case 3:
      dam = (int)((double)dam * 0.25);
      break;
    default:
      break;
    }
  take_hit (dam, kb_str);
  if (inven_damage_count (3, 5) > 0)
    {
      msg_print ("There is an acrid smell coming from your pack!");
    }
}

void
poison_gas (int dam, const char *kb_str)
{
  /* Exact moria.obj proc_1d78e: poisoned += randint(dam) + 10 */
  take_hit (dam, kb_str);
  py.flags.poisoned += randint (dam > 1 ? dam : 1) + 10;
  prt_poisoned ();
}

void
corrode_gas (const char *kb_str)
{
  /* Exact moria.obj proc_1d6fd: if !minus_ac -> randint(4), inven_damage(...,
   * 5) */
  if (!minus_ac ())
    {
      take_hit (randint (4), kb_str != NULL ? kb_str : "corrosion gas.");
    }
  if (inven_damage_count (3, 5) > 0)
    {
      msg_print ("There is an acrid smell coming from your pack.");
    }
}

void
print_monsters (void)
{
  /* Exact moria.obj proc_124a1: full Monster Dictionary output */
  FILE *fp;
  vtype fname, attstr;
  int i;

  prt ("File name: ", 1, 1);
  if (!get_string (fname, 1, 12, 64) || fname[0] == '\0')
    {
      erase_line (1, 1);
      return;
    }
  fp = fopen (fname, "w");
  if (fp == NULL)
    {
      erase_line (1, 1);
      return;
    }
  prt ("Writing Monster Dictionary...", 1, 1);
  for (i = 1; i <= MAX_CREATURES; i++)
    {
      const creature_type *c = &c_list[i];
      const char *p;

      fprintf (fp, "--------------------------------------------\n");
      fprintf (fp, "%3d  %-30s     (%c)\n", i, c->name, c->cchar);
      fprintf (fp, "     Speed =%2d  Level     =%2d  Exp =%5d\n", c->speed,
               c->level, c->mexp);
      fprintf (fp, "     AC    =%2d  Eye-sight =%2d  HD  =%s\n", c->ac, c->aaf,
               c->hd);

      if ((c->cmove & 0x00080000UL) != 0UL)
        fprintf (fp, "     Creature Eats/kills other creatures.\n");
      if ((c->cdefense & 0x00002000UL) != 0UL)
        fprintf (fp, "     Creature is a dragon.\n");
      if ((c->cdefense & 0x00004000UL) != 0UL)
        fprintf (fp, "     Creature is a monster.\n");
      if ((c->cdefense & 0x00008000UL) != 0UL)
        fprintf (fp, "     Creature is evil.\n");
      if ((c->cdefense & 0x00010000UL) != 0UL)
        fprintf (fp, "     Creature is undead.\n");
      if ((c->cdefense & 0x00020000UL) != 0UL)
        fprintf (fp, "     Creature harmed by cold.\n");
      if ((c->cdefense & 0x00040000UL) != 0UL)
        fprintf (fp, "     Creature harmed by fire.\n");
      if ((c->cdefense & 0x20000000UL) != 0UL)
        fprintf (fp, "     Creature harmed by blue light.\n");
      if ((c->cdefense & 0x40000000UL) != 0UL)
        fprintf (fp, "     Creature harmed by Stone-to-Mud.\n");
      if ((c->cmove & 0x00010000UL) != 0UL)
        fprintf (fp, "     Creature is invisible.\n");
      if ((c->cmove & 0x00100000UL) != 0UL)
        fprintf (fp, "     Creature picks up objects.\n");
      if ((c->cmove & 0x00200000UL) != 0UL)
        fprintf (fp, "     Creature multiplies.\n");
      if ((c->cmove & 0x01000000UL) != 0UL)
        fprintf (fp, "     Carries object(s).\n");
      if ((c->cmove & 0x02000000UL) != 0UL)
        fprintf (fp, "     Carries gold, gems, ect.\n");
      if ((c->cmove & 0x04000000UL) != 0UL)
        fprintf (fp, "       Has object/gold 60%% of time.\n");
      if ((c->cmove & 0x08000000UL) != 0UL)
        fprintf (fp, "       Has object/gold 90%% of time.\n");
      if ((c->cmove & 0x10000000UL) != 0UL)
        fprintf (fp, "       Has 1d2 object(s)/gold.\n");
      if ((c->cmove & 0x20000000UL) != 0UL)
        fprintf (fp, "       Has 2d2 object(s)/gold.\n");
      if ((c->cmove & 0x40000000UL) != 0UL)
        fprintf (fp, "       Has 4d2 object(s)/gold.\n");

      if (c->spells != 0UL)
        {
          fprintf (fp, "   --Spells/Dragon Breath =\n");
          fprintf (fp, "       Casts spells 1 out of %lu turns.\n",
                   (unsigned long)(c->spells & 0x0FUL));
          if ((c->spells & 0x00000010UL) != 0UL)
            fprintf (fp, "       Can teleport short.\n");
          if ((c->spells & 0x00000020UL) != 0UL)
            fprintf (fp, "       Can teleport long.\n");
          if ((c->spells & 0x00000040UL) != 0UL)
            fprintf (fp, "       Teleport player to itself.\n");
          if ((c->spells & 0x00000080UL) != 0UL)
            fprintf (fp, "       Cause light wounds.\n");
          if ((c->spells & 0x00000100UL) != 0UL)
            fprintf (fp, "       Cause serious wounds.\n");
          if ((c->spells & 0x00000200UL) != 0UL)
            fprintf (fp, "       Hold person.\n");
          if ((c->spells & 0x00000400UL) != 0UL)
            fprintf (fp, "       Cause blindness.\n");
          if ((c->spells & 0x00000800UL) != 0UL)
            fprintf (fp, "       Cause confusion.\n");
          if ((c->spells & 0x00001000UL) != 0UL)
            fprintf (fp, "       Cause fear.\n");
          if ((c->spells & 0x00002000UL) != 0UL)
            fprintf (fp, "       Summon a monster.\n");
          if ((c->spells & 0x00004000UL) != 0UL)
            fprintf (fp, "       Summon an undead.\n");
          if ((c->spells & 0x00008000UL) != 0UL)
            fprintf (fp, "       Slow person.\n");
          if ((c->spells & 0x00080000UL) != 0UL)
            fprintf (fp, "       Breaths Lightning Dragon Breath.\n");
          if ((c->spells & 0x00100000UL) != 0UL)
            fprintf (fp, "       Breaths Gas Dragon Breath.\n");
          if ((c->spells & 0x00200000UL) != 0UL)
            fprintf (fp, "       Breaths Acid Dragon Breath.\n");
          if ((c->spells & 0x00400000UL) != 0UL)
            fprintf (fp, "       Breaths Frost Dragon Breath.\n");
          if ((c->spells & 0x00800000UL) != 0UL)
            fprintf (fp, "       Breaths Fire Dragon Breath.\n");
        }

      fprintf (fp, "   --Movement =\n");
      if ((c->cmove & 0x00000001UL) != 0UL)
        fprintf (fp, "       Move only to attack.\n");
      if ((c->cmove & 0x00000002UL) != 0UL)
        fprintf (fp, "       Move and attack normally.\n");
      if ((c->cmove & 0x00000008UL) != 0UL)
        fprintf (fp, "       20%% random movement.\n");
      if ((c->cmove & 0x00000010UL) != 0UL)
        fprintf (fp, "       40%% random movement.\n");
      if ((c->cmove & 0x00000020UL) != 0UL)
        fprintf (fp, "       75%% random movement.\n");
      if ((c->cmove & 0x00020000UL) != 0UL)
        fprintf (fp, "       Can open doors.\n");
      if ((c->cmove & 0x00040000UL) != 0UL)
        fprintf (fp, "       Can phase through walls.\n");

      fprintf (fp, "   --Creature attacks =\n");
      p = c->damage;
      while (*p != '\0')
        {
          int atype = 0, adesc = 0;
          char dstr[16];
          const char *verb;
          const char *kind;

          dstr[0] = '\0';
          if (sscanf (p, "%d %d %15[^|]", &atype, &adesc, dstr) >= 2)
            {
              switch (adesc)
                {
                case 1:
                  verb = "       Hits for ";
                  break;
                case 2:
                  verb = "       Bites for ";
                  break;
                case 3:
                  verb = "       Claws for ";
                  break;
                case 4:
                  verb = "       Stings for ";
                  break;
                case 5:
                  verb = "       Touches for ";
                  break;
                case 6:
                  verb = "       Kicks for ";
                  break;
                case 7:
                  verb = "       Gazes for ";
                  break;
                case 8:
                  verb = "       Breathes for ";
                  break;
                case 9:
                  verb = "       Spits for ";
                  break;
                default:
                  verb = "     **Unkown value** ";
                  break;
                }
              switch (atype)
                {
                case 1:
                  kind = "normal damage.";
                  break;
                case 2:
                  kind = "lowering strength.";
                  break;
                case 3:
                  kind = "confusion.";
                  break;
                case 4:
                  kind = "fear.";
                  break;
                case 5:
                  kind = "fire damage.";
                  break;
                case 6:
                  kind = "acid damage.";
                  break;
                case 7:
                  kind = "cold damage.";
                  break;
                case 8:
                  kind = "lightning damage.";
                  break;
                case 9:
                  kind = "corrosion damage.";
                  break;
                case 10:
                  kind = "blindness.";
                  break;
                case 11:
                  kind = "paralyzation.";
                  break;
                case 12:
                  kind = "stealing money.";
                  break;
                case 13:
                  kind = "stealing object.";
                  break;
                case 14:
                  kind = "poison damage.";
                  break;
                case 15:
                  kind = "lose dexterity.";
                  break;
                case 16:
                  kind = "lose constitution.";
                  break;
                case 17:
                  kind = "lose intelligence.";
                  break;
                case 18:
                  kind = "lose wisdom.";
                  break;
                case 19:
                  kind = "lose experience.";
                  break;
                default:
                  kind = "**Unknown value**";
                  break;
                }
              sprintf (attstr, "%s%s (%s)", verb, kind, dstr);
              fprintf (fp, "%s\n", attstr);
            }
          p = strchr (p, '|');
          if (p == NULL)
            {
              break;
            }
          p++;
        }
    }
  fclose (fp);
  prt ("Completed.", 1, 1);
}
