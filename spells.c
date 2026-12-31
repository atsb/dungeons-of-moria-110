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

boolean
light_area (int y, int x)
{
  int i, j;

  msg_print ("You are surrounded by a white light.");
  for (i = y - 1; i <= y + 1; i++)
    {
      for (j = x - 1; j <= x + 1; j++)
        {
          if (in_bounds (i, j))
            {
              cave[i][j].pl = TRUE;
              lite_spot (i, j);
            }
        }
    }
  light_room (y, x);
  return TRUE;
}

boolean
unlight_area (int y, int x)
{
  /* Exact moria.obj proc_22e36: unlights 11x33 room block if in lit room,
   * else 3x3 */
  int i, j;

  msg_print ("Darkness surrounds you...");
  if (cave[y][x].fval == lopen_floor.ftval
      || cave[y][x].fval == dopen_floor.ftval)
    {
      int r1 = ((y - 1) / 11) * 11 + 1;
      int c1 = ((x - 1) / 33) * 33 + 1;
      int r2 = r1 + 10;
      int c2 = c1 + 32;
      for (i = r1; i <= r2; i++)
        {
          for (j = c1; j <= c2; j++)
            {
              if (in_bounds (i, j) && cave[i][j].pl)
                {
                  cave[i][j].pl = FALSE;
                  if (cave[i][j].fval == lopen_floor.ftval)
                    {
                      cave[i][j].fval = (worlint)dopen_floor.ftval;
                    }
                  lite_spot (i, j);
                }
            }
        }
      return TRUE;
    }
  for (i = y - 1; i <= y + 1; i++)
    {
      for (j = x - 1; j <= x + 1; j++)
        {
          if (in_bounds (i, j))
            {
              cave[i][j].pl = FALSE;
              lite_spot (i, j);
            }
        }
    }
  return TRUE;
}

boolean
map_area (void)
{
  /* Exact moria.obj proc_2313b */
  int i, j, k, l, rmin, rmax, cmin, cmax;

  rmin = panel_row_min - randint (10);
  rmax = panel_row_max + randint (10);
  cmin = panel_col_min - randint (20);
  cmax = panel_col_max + randint (20);
  for (i = rmin; i <= rmax; i++)
    {
      for (j = cmin; j <= cmax; j++)
        {
          if (in_bounds (i, j) && cave[i][j].fval < 250)
            {
              for (k = i - 1; k <= i + 1; k++)
                {
                  for (l = j - 1; l <= j + 1; l++)
                    {
                      if (in_bounds (k, l))
                        {
                          if (cave[k][l].fval > 100)
                            {
                              cave[k][l].pl = TRUE;
                            }
                          else if (cave[k][l].tptr > 0)
                            {
                              cave[k][l].fm = TRUE;
                            }
                        }
                    }
                }
            }
        }
    }
  prt_map ();
  return TRUE;
}

boolean
detect_sdoor (void)
{
  int i, j;
  boolean found = FALSE;

  for (i = panel_row_min; i <= panel_row_max; i++)
    {
      for (j = panel_col_min; j <= panel_col_max; j++)
        {
          int t = cave[i][j].tptr;
          if (t > 0 && t_list[t].tval == 109)
            {
              t_list[t] = door_list[2];
              cave[i][j].fm = TRUE;
              cave[i][j].pl = TRUE;
              lite_spot (i, j);
              found = TRUE;
            }
        }
    }
  return found;
}

boolean
detect_trap (void)
{
  int i, j;
  boolean found = FALSE;

  for (i = panel_row_min; i <= panel_row_max; i++)
    {
      for (j = panel_col_min; j <= panel_col_max; j++)
        {
          int t = cave[i][j].tptr;
          if (t > 0 && t_list[t].tval == 101)
            {
              change_trap (i, j);
              cave[i][j].tl = TRUE;
              found = TRUE;
            }
          else if (t > 0 && t_list[t].tval == 2)
            {
              known2 (t_list[t].name);
            }
        }
    }
  return found;
}

boolean
detect_treasure (void)
{
  int i, j;
  boolean found = FALSE;

  for (i = panel_row_min; i <= panel_row_max; i++)
    {
      for (j = panel_col_min; j <= panel_col_max; j++)
        {
          int t = cave[i][j].tptr;
          if (t > 0 && t_list[t].tval == 100)
            {
              cave[i][j].fm = TRUE;
              lite_spot (i, j);
              found = TRUE;
            }
        }
    }
  return found;
}

boolean
detect_object (void)
{
  int i, j;
  boolean found = FALSE;

  for (i = panel_row_min; i <= panel_row_max; i++)
    {
      for (j = panel_col_min; j <= panel_col_max; j++)
        {
          int t = cave[i][j].tptr;
          if (t > 0 && t_list[t].tval < 100)
            {
              cave[i][j].fm = TRUE;
              lite_spot (i, j);
              found = TRUE;
            }
        }
    }
  return found;
}

boolean
detect_monsters (void)
{
  int i;
  boolean found = FALSE;

  for (i = muptr; i != 0; i = m_list[i].nptr)
    {
      if (panel_contains (m_list[i].fy, m_list[i].fx))
        {
          m_list[i].ml = TRUE;
          lite_spot (m_list[i].fy, m_list[i].fx);
          found = TRUE;
        }
    }
  if (found)
    {
      msg_print ("You sense the presense of monsters!");
    }
  return found;
}

boolean
detect_evil (void)
{
  int i;
  boolean found = FALSE;

  for (i = muptr; i != 0; i = m_list[i].nptr)
    {
      if ((c_list[m_list[i].mptr].cdefense & 0x00008000UL) != 0UL
          && panel_contains (m_list[i].fy, m_list[i].fx))
        {
          m_list[i].ml = TRUE;
          lite_spot (m_list[i].fy, m_list[i].fx);
          found = TRUE;
        }
    }
  if (found)
    {
      msg_print ("You sense the presence of evil!");
    }
  return found;
}

boolean
detect_invisible (void)
{
  /* Exact moria.obj proc_22c62: reveals invisible monsters on current panel */
  int i;
  boolean found = FALSE;

  for (i = muptr; i != 0; i = m_list[i].nptr)
    {
      if (panel_contains (m_list[i].fy, m_list[i].fx)
          && (c_list[m_list[i].mptr].cmove & 0x00010000UL) != 0UL)
        {
          m_list[i].ml = TRUE;
          lite_spot (m_list[i].fy, m_list[i].fx);
          found = TRUE;
        }
    }
  if (found)
    {
      msg_print ("You sense the presence of invisible creatures!");
    }
  return found;
}

void
teleport (int dis)
{
  int oy, ox, ny, nx, tries;

  oy = char_row;
  ox = char_col;
  for (tries = 0; tries < 500; tries++)
    {
      ny = randint (cur_height - 2) + 1;
      nx = randint (cur_width - 2) + 1;
      if (cave[ny][nx].fopen && cave[ny][nx].cptr == 0
          && distance (oy, ox, ny, nx) <= dis)
        {
          char_row = ny;
          char_col = nx;
          get_panel (char_row, char_col);
          move_light (oy, ox, char_row, char_col);
          prt_map ();
          check_view ();
          return;
        }
    }
}

static boolean
breath_destroys_tval (int typ, int tval)
{
  /* Exact moria.obj $PDATA obj_set bitmaps at 0x05bc0, 0x05bf0, 0x05c20 */
  if (typ == 3) /* Acid */
    {
      switch (tval)
        {
        case 1:
        case 12:
        case 20:
        case 21:
        case 22:
        case 30:
        case 31:
        case 32:
        case 36:
        case 55:
        case 70:
        case 71:
        case 80:
        case 90:
        case 91:
          return TRUE;
        default:
          return FALSE;
        }
    }
  if (typ == 4) /* Frost */
    {
      return (tval == 75 || tval == 76) ? TRUE : FALSE;
    }
  if (typ == 5) /* Fire */
    {
      switch (tval)
        {
        case 1:
        case 11:
        case 12:
        case 20:
        case 21:
        case 22:
        case 30:
        case 31:
        case 32:
        case 36:
        case 55:
        case 70:
        case 71:
        case 75:
        case 76:
        case 80:
        case 90:
        case 91:
        case 104:
        case 105:
          return TRUE;
        default:
          return FALSE;
        }
    }
  return FALSE;
}

void
breath (int typ, int y, int x, int dam_hp, const char *ddesc)
{
  /* Exact moria.obj proc_26307: dam = hp / 3, destroys matching floor items,
   * hurts/kills monsters in radius 2, then hits player */
  int i, j, dam, hits;
  u32 resist_mask, vuln_mask;

  (void)y;
  (void)x;
  dam = dam_hp / 3;
  if (dam < 1)
    {
      dam = 1;
    }
  hits = 0;
  resist_mask = 0UL;
  vuln_mask = 0UL;
  switch (typ)
    {
    case 1: /* Lightning */
      resist_mask = 0x00080000UL;
      vuln_mask = 0x20000000UL;
      break;
    case 2: /* Gas */
      resist_mask = 0x00100000UL;
      vuln_mask = 0UL;
      break;
    case 3: /* Acid */
      resist_mask = 0x00200000UL;
      vuln_mask = 0UL;
      break;
    case 4: /* Frost */
      resist_mask = 0x00400000UL;
      vuln_mask = 0x00020000UL;
      break;
    case 5: /* Fire */
      resist_mask = 0x00800000UL;
      vuln_mask = 0x00040000UL;
      break;
    default:
      break;
    }

  for (i = char_row - 2; i <= char_row + 2; i++)
    {
      for (j = char_col - 2; j <= char_col + 2; j++)
        {
          if (in_bounds (i, j) && distance (char_row, char_col, i, j) <= 2)
            {
              int t = cave[i][j].tptr;
              if (t > 0 && breath_destroys_tval (typ, t_list[t].tval))
                {
                  pusht (t);
                  cave[i][j].tptr = 0;
                  if (t_list[t].tval == 105)
                    {
                      cave[i][j].fopen = TRUE;
                    }
                }
              if (cave[i][j].fopen && cave[i][j].cptr > 0)
                {
                  int mptr = cave[i][j].cptr;
                  int cidx = m_list[mptr].mptr;
                  if ((c_list[cidx].spells & resist_mask) == 0UL)
                    {
                      int mdam = dam;
                      if (vuln_mask != 0UL
                          && (c_list[cidx].cdefense & vuln_mask) != 0UL)
                        {
                          mdam *= 2;
                        }
                      hits++;
                      m_list[mptr].hp = (worlint)(m_list[mptr].hp - mdam);
                      m_list[mptr].csleep = 0;
                      if (m_list[mptr].hp < 0)
                        {
                          monster_death (m_list[mptr].fy, m_list[mptr].fx,
                                         c_list[cidx].cmove);
                          delete_monster (mptr);
                        }
                    }
                }
            }
        }
    }
  if (hits == 1)
    {
      msg_print ("There is a scream of agony nearby!");
    }
  else if (hits > 1)
    {
      msg_print ("There are several screams of agony nearby!");
    }
  for (i = char_row - 2; i <= char_row + 2; i++)
    {
      for (j = char_col - 2; j <= char_col + 2; j++)
        {
          if (in_bounds (i, j) && distance (char_row, char_col, i, j) <= 2)
            {
              lite_spot (i, j);
            }
        }
    }
  switch (typ)
    {
    case 1:
      light_dam (dam, ddesc);
      break;
    case 2:
      poison_gas (dam, ddesc);
      break;
    case 3:
      acid_dam (dam, ddesc);
      break;
    case 4:
      cold_dam (dam, ddesc);
      break;
    case 5:
      fire_dam (dam, ddesc);
      break;
    default:
      take_hit (dam, ddesc);
      break;
    }
}

static u32
bolt_vuln_mask (int typ)
{
  if (typ == 4)
    {
      return 0x00020000UL;
    }
  if (typ == 5)
    {
      return 0x00040000UL;
    }
  return 0UL;
}

boolean
fire_bolt (int typ, int dir, int y, int x, int dam, const char *bolt_typ)
{
  /* Exact moria.obj proc_23b6c: 3x damage if monster cdefense matches
   * vulnerability bit */
  int steps;
  u32 vuln = bolt_vuln_mask (typ);
  vtype msg;

  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x) || !cave[y][x].fopen)
        {
          break;
        }
      if (cave[y][x].cptr > 0)
        {
          int mptr = cave[y][x].cptr;
          int cidx = m_list[mptr].mptr;
          int hit_dam = dam;
          sprintf (msg, "The %s strikes the %s.", bolt_typ, c_list[cidx].name);
          msg_print (msg);
          if (vuln != 0UL && (c_list[cidx].cdefense & vuln) != 0UL)
            {
              hit_dam *= 3;
            }
          if (mon_take_hit (mptr, hit_dam) > 0)
            {
              sprintf (msg, "The %s dies in a fit of agony.",
                       c_list[cidx].name);
              msg_print (msg);
            }
          return TRUE;
        }
    }
  return TRUE;
}

boolean
fire_ball (int typ, int dir, int y, int x, int dam_hp, const char *descrip)
{
  /* Exact moria.obj proc_23d4a: 3x cdefense vulnerability before /(d+1) */
  int steps, i, j, hits, kills;
  u32 vuln = bolt_vuln_mask (typ);
  vtype msg;

  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x))
        {
          break;
        }
      if (!cave[y][x].fopen || cave[y][x].cptr > 0)
        {
          break;
        }
    }
  hits = 0;
  kills = 0;
  for (i = y - 2; i <= y + 2; i++)
    {
      for (j = x - 2; j <= x + 2; j++)
        {
          if (in_bounds (i, j) && cave[i][j].fopen && cave[i][j].cptr > 0)
            {
              int mptr = cave[i][j].cptr;
              int cidx = m_list[mptr].mptr;
              int d = distance (y, x, i, j);
              int base = dam_hp;
              int hit;
              hits++;
              if (vuln != 0UL && (c_list[cidx].cdefense & vuln) != 0UL)
                {
                  base *= 3;
                }
              hit = base / (d + 1);
              if (mon_take_hit (mptr, hit) > 0)
                {
                  kills++;
                }
            }
        }
    }
  if (hits == 1)
    {
      sprintf (msg, "The %s explodes enveloping a creature!", descrip);
      msg_print (msg);
    }
  else if (hits > 1)
    {
      sprintf (msg, "The %s explodes enveloping several creatures!", descrip);
      msg_print (msg);
    }
  if (kills == 1)
    {
      msg_print ("There is a scream of agony!");
    }
  else if (kills > 1)
    {
      msg_print ("There are several screams of agony!");
    }
  return TRUE;
}

boolean
ident_spell (void)
{
  int item_val;
  boolean redr = FALSE;
  vtype desc, msg;

  if (!get_item (&item_val, "Item you wish identified?", &redr, 1, inven_ctr))
    {
      if (redr)
        {
          draw_cave ();
        }
      return FALSE;
    }
  if (redr)
    {
      draw_cave ();
    }
  identify (inventory[item_val].tval, inventory[item_val].subval);
  known1 (inventory[item_val].name);
  known2 (inventory[item_val].name);
  objdes_item (desc, &inventory[item_val], TRUE);
  sprintf (msg, "%c) %s", (char)('a' + item_val - 1), desc);
  msg_print (msg);
  return TRUE;
}

boolean
enchant (int *plusses)
{
  int chance = 0;

  if (*plusses > 0)
    {
      switch (*plusses)
        {
        case 1:
          chance = 40;
          break;
        case 2:
          chance = 100;
          break;
        case 3:
          chance = 200;
          break;
        case 4:
          chance = 400;
          break;
        case 5:
          chance = 600;
          break;
        default:
          chance = 900;
          break;
        }
    }
  if (randint (1000) > chance)
    {
      (*plusses)++;
      return TRUE;
    }
  return FALSE;
}

boolean
hp_monster (int dir, int y, int x, int dam)
{
  /* Exact moria.obj proc_241d2 */
  int steps;
  vtype msg;

  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x) || !cave[y][x].fopen)
        {
          break;
        }
      if (cave[y][x].cptr > 0)
        {
          int mptr = cave[y][x].cptr;
          int killed = mon_take_hit (mptr, dam);
          if (killed > 0)
            {
              sprintf (msg, "The %s dies in a fit of agony.",
                       c_list[killed].name);
              msg_print (msg);
              return TRUE;
            }
          return (dam < 0) ? TRUE : FALSE;
        }
    }
  return FALSE;
}

boolean
sleep_monster (int dir, int y, int x)
{
  /* Exact moria.obj proc_24499 */
  int steps;
  vtype msg;

  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x) || !cave[y][x].fopen)
        {
          break;
        }
      if (cave[y][x].cptr > 0)
        {
          int mp = cave[y][x].cptr;
          int mid = m_list[mp].mptr;
          if (randint (100) > (int)c_list[mid].level * 5
              && (c_list[mid].cdefense & 0x00010000UL) == 0UL)
            {
              sprintf (msg, "The %s is unaffected.", c_list[mid].name);
              msg_print (msg);
            }
          else
            {
              m_list[mp].csleep = 500;
              sprintf (msg, "The %s falls asleep.", c_list[mid].name);
              msg_print (msg);
            }
          return TRUE;
        }
    }
  return FALSE;
}

boolean
sleep_monsters1 (int y, int x)
{
  /* Exact moria.obj proc_2282d */
  int i, j;
  boolean hit = FALSE;
  vtype msg;

  for (i = y - 1; i <= y + 1; i++)
    {
      for (j = x - 1; j <= x + 1; j++)
        {
          if (in_bounds (i, j) && cave[i][j].cptr > 0)
            {
              int mp = cave[i][j].cptr;
              int mid = m_list[mp].mptr;
              hit = TRUE;
              if (randint (100) > (int)c_list[mid].level * 5
                  && (c_list[mid].cdefense & 0x00010000UL) == 0UL)
                {
                  sprintf (msg, "The %s is unaffected.", c_list[mid].name);
                  msg_print (msg);
                }
              else
                {
                  m_list[mp].csleep = 500;
                  sprintf (msg, "The %s falls asleep.", c_list[mid].name);
                  msg_print (msg);
                }
            }
        }
    }
  return hit;
}

boolean
sleep_monsters2 (void)
{
  int i;
  boolean hit = FALSE;

  for (i = muptr; i != 0; i = m_list[i].nptr)
    {
      if (m_list[i].ml)
        {
          m_list[i].csleep = 500;
          hit = TRUE;
        }
    }
  return hit;
}

boolean
confuse_monster (int dir, int y, int x)
{
  /* Exact moria.obj proc_24335 */
  int steps;
  vtype msg;

  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x) || !cave[y][x].fopen)
        {
          break;
        }
      if (cave[y][x].cptr > 0)
        {
          int mp = cave[y][x].cptr;
          int mid = m_list[mp].mptr;
          if (randint (100) > (int)c_list[mid].level * 5
              && (c_list[mid].cdefense & 0x00010000UL) == 0UL)
            {
              sprintf (msg, "The %s is unaffected.", c_list[mid].name);
              msg_print (msg);
            }
          else
            {
              m_list[mp].confused = TRUE;
              m_list[mp].csleep = 0;
              sprintf (msg, "The %s falls asleep.", c_list[mid].name);
              msg_print (msg);
            }
          return TRUE;
        }
    }
  return FALSE;
}

boolean
td_destroy (void)
{
  int i, j;
  boolean hit = FALSE;

  for (i = char_row - 1; i <= char_row + 1; i++)
    {
      for (j = char_col - 1; j <= char_col + 1; j++)
        {
          if (in_bounds (i, j) && cave[i][j].tptr > 0)
            {
              int tv = t_list[cave[i][j].tptr].tval;
              if (tv == 101 || tv == 102 || tv == 104 || tv == 105
                  || tv == 109)
                {
                  pusht (cave[i][j].tptr);
                  cave[i][j].tptr = 0;
                  cave[i][j].fopen = TRUE;
                  lite_spot (i, j);
                  hit = TRUE;
                }
            }
        }
    }
  return hit;
}

boolean
td_destroy2 (int dir, int y, int x)
{
  /* Exact moria.obj proc_24c85: travels open tiles, destroys trap/door on
   * stopping non-open tile */
  int steps;
  boolean hit = FALSE;

  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x))
        {
          break;
        }
      if (!cave[y][x].fopen)
        {
          if (cave[y][x].tptr > 0)
            {
              int tv = t_list[cave[y][x].tptr].tval;
              if (tv == 101 || tv == 102 || tv == 104 || tv == 105
                  || tv == 109)
                {
                  pusht (cave[y][x].tptr);
                  cave[y][x].tptr = 0;
                  cave[y][x].fopen = TRUE;
                  lite_spot (y, x);
                  msg_print ("There is a bright flash of light!");
                  hit = TRUE;
                }
            }
          break;
        }
    }
  return hit;
}

boolean
poly_monster (int dir, int y, int x)
{
  /* Exact moria.obj proc_24d37: delete & place fresh monster */
  int steps;

  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x) || !cave[y][x].fopen)
        {
          break;
        }
      if (cave[y][x].cptr > 0)
        {
          int mptr = cave[y][x].cptr;
          int nm = randint (m_level[30] > 0 ? m_level[30] : MAX_CREATURES)
                   + m_level[0];
          if (nm > MAX_CREATURES)
            nm = MAX_CREATURES;
          delete_monster (mptr);
          place_monster (y, x, nm, FALSE);
          lite_spot (y, x);
          return panel_contains (y, x) ? TRUE : FALSE;
        }
    }
  return FALSE;
}

boolean
build_wall (int dir, int y, int x)
{
  /* Exact moria.obj proc_24d8c: line of up to 10 quartz walls, deletes items
   * & deals 2d8 to monsters */
  int steps = 0;
  boolean built = FALSE;

  while (steps < 10 && move_dir (dir, &y, &x) && cave[y][x].fopen)
    {
      if (cave[y][x].tptr > 0)
        {
          pusht (cave[y][x].tptr);
          cave[y][x].tptr = 0;
        }
      if (cave[y][x].cptr > 0)
        {
          mon_take_hit (cave[y][x].cptr, damroll ("2d8"));
        }
      cave[y][x].fval = (worlint)rock_wall3.ftval;
      cave[y][x].fchar = rock_wall3.ftchar;
      cave[y][x].fopen = FALSE;
      cave[y][x].fm = FALSE;
      lite_spot (y, x);
      steps++;
      built = TRUE;
    }
  return built;
}

boolean
clone_monster (int dir, int y, int x)
{
  /* Exact moria.obj proc_24eef: spawns clone on adjacent open empty tile */
  int steps, tries, ny, nx;

  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x) || !cave[y][x].fopen)
        {
          break;
        }
      if (cave[y][x].cptr > 0)
        {
          int mptr = cave[y][x].cptr;
          int mid = m_list[mptr].mptr;
          for (tries = 0; tries < 20; tries++)
            {
              ny = y + randint (3) - 2;
              nx = x + randint (3) - 2;
              if (in_bounds (ny, nx) && cave[ny][nx].fopen
                  && cave[ny][nx].cptr == 0
                  && !(ny == char_row && nx == char_col))
                {
                  place_monster (ny, nx, mid, FALSE);
                  break;
                }
            }
          return (panel_contains (y, x) && m_list[mptr].ml) ? TRUE : FALSE;
        }
    }
  return FALSE;
}

boolean
teleport_monster (int dir, int y, int x)
{
  int steps;

  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x) || !cave[y][x].fopen)
        {
          break;
        }
      if (cave[y][x].cptr > 0)
        {
          int mptr = cave[y][x].cptr;
          int tries, ny, nx;
          for (tries = 0; tries < 100; tries++)
            {
              ny = randint (cur_height - 2) + 1;
              nx = randint (cur_width - 2) + 1;
              if (cave[ny][nx].fopen && cave[ny][nx].cptr == 0)
                {
                  cave[y][x].cptr = 0;
                  m_list[mptr].fy = (worlint)ny;
                  m_list[mptr].fx = (worlint)nx;
                  cave[ny][nx].cptr = (worlint)mptr;
                  m_list[mptr].ml = FALSE;
                  lite_spot (y, x);
                  update_mon (mptr);
                  return TRUE;
                }
            }
        }
    }
  return FALSE;
}

boolean
disarm_all (int dir, int y, int x)
{
  int steps;
  boolean hit = FALSE;

  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x) || !cave[y][x].fopen)
        {
          break;
        }
      if (cave[y][x].tptr > 0)
        {
          int t = cave[y][x].tptr;
          int tv = t_list[t].tval;
          if (tv == 101 || tv == 102)
            {
              pusht (t);
              cave[y][x].tptr = 0;
              lite_spot (y, x);
              hit = TRUE;
            }
          else if (tv == 2 && t_list[t].p1 > 0)
            {
              char *pos;
              t_list[t].p1 = 0;
              msg_print ("Click!");
              pos = strstr (t_list[t].name, " (");
              if (pos != NULL)
                {
                  *pos = '\0';
                }
              if (strlen (t_list[t].name) + 11 < sizeof (t_list[t].name))
                {
                  strcat (t_list[t].name, " (Unlocked)");
                }
              known2 (t_list[t].name);
              hit = TRUE;
            }
        }
    }
  return hit;
}

boolean
light_line (int dir, int y, int x)
{
  /* Exact moria.obj proc_237a6: shimmering blue light, 1d20 vs cdefense bit
   * 0x20000000 */
  int steps;
  vtype msg;

  msg_print ("A line of shimmering blue light appears!");
  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x))
        {
          break;
        }
      if (cave[y][x].fval == lopen_floor.ftval && !cave[y][x].pl)
        {
          light_room (y, x);
        }
      else
        {
          cave[y][x].pl = TRUE;
          lite_spot (y, x);
        }
      if (cave[y][x].cptr > 0)
        {
          int mp = cave[y][x].cptr;
          int mid = m_list[mp].mptr;
          if ((c_list[mid].cdefense & 0x20000000UL) != 0UL)
            {
              sprintf (msg, "The %s wails out in pain!", c_list[mid].name);
              msg_print (msg);
              if (mon_take_hit (mp, damroll ("1d20")) > 0)
                {
                  sprintf (msg, "The %s dies in a fit of agony.",
                           c_list[mid].name);
                  msg_print (msg);
                }
            }
        }
      if (!cave[y][x].fopen)
        {
          break;
        }
    }
  return TRUE;
}

boolean
starlite (int y, int x)
{
  int d;

  for (d = 1; d <= 9; d++)
    {
      if (d != 5)
        {
          light_line (d, y, x);
        }
    }
  return TRUE;
}

boolean
drain_life (int dir, int y, int x)
{
  return fire_bolt (0, dir, y, x, 50, "Black Sphere");
}

boolean
speed_monster (int dir, int y, int x, int spd)
{
  /* Exact moria.obj proc_242bd: modifies cspeed and wakes monster */
  int steps;

  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x) || !cave[y][x].fopen)
        {
          break;
        }
      if (cave[y][x].cptr > 0)
        {
          int mp = cave[y][x].cptr;
          m_list[mp].cspeed = (worlint)(m_list[mp].cspeed + spd);
          m_list[mp].csleep = 0;
          return TRUE;
        }
    }
  return FALSE;
}

boolean
speed_monsters (int spd)
{
  int i;
  boolean hit = FALSE;

  for (i = muptr; i != 0; i = m_list[i].nptr)
    {
      if (m_list[i].ml)
        {
          m_list[i].cspeed = (worlint)(m_list[i].cspeed + spd);
          hit = TRUE;
        }
    }
  return hit;
}

boolean
wall_to_mud (int dir, int y, int x)
{
  int steps;
  vtype msg;

  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x))
        {
          break;
        }
      if (cave[y][x].fval == boundry_wall.ftval)
        {
          break;
        }
      if (cave[y][x].cptr > 0)
        {
          int mp = cave[y][x].cptr;
          int mid = m_list[mp].mptr;
          if ((c_list[mid].cdefense & 0x40000000UL) != 0UL)
            {
              sprintf (msg, "The %s wails out in pain!", c_list[mid].name);
              msg_print (msg);
              if (mon_take_hit (mp, 100) > 0)
                {
                  sprintf (msg, "The %s dies in a fit of agony.",
                           c_list[mid].name);
                  msg_print (msg);
                }
              return TRUE;
            }
        }
      if (cave[y][x].tptr > 0)
        {
          vtype desc;
          objdes_item (desc, &t_list[cave[y][x].tptr], FALSE);
          sprintf (msg, "The %s turns into mud.", desc);
          msg_print (msg);
          pusht (cave[y][x].tptr);
          cave[y][x].tptr = 0;
          cave[y][x].fopen = TRUE;
          lite_spot (y, x);
          return TRUE;
        }
      if (SET_IN (wall_set, cave[y][x].fval))
        {
          cave[y][x].fval = (worlint)corr_floor1.ftval;
          cave[y][x].fchar = corr_floor1.ftchar;
          cave[y][x].fopen = TRUE;
          lite_spot (y, x);
          msg_print ("The wall turns into mud.");
          return TRUE;
        }
    }
  return FALSE;
}

void
teleport_to (int ny, int nx)
{
  /* Exact moria.obj proc_250b2: teleport player to open tile near (ny, nx) */
  int dis = 1, ctr = 0, ty, tx, oy, ox;

  do
    {
      ty = ny + randint (dis * 2 + 1) - dis - 1;
      tx = nx + randint (dis * 2 + 1) - dis - 1;
      ctr++;
      if (ctr > 9)
        {
          ctr = 0;
          dis++;
        }
      if (dis > 25)
        {
          return;
        }
    }
  while (!in_bounds (ty, tx) || !cave[ty][tx].fopen || cave[ty][tx].cptr != 0);

  oy = char_row;
  ox = char_col;
  char_row = ty;
  char_col = tx;
  get_panel (char_row, char_col);
  move_light (oy, ox, char_row, char_col);
  prt_map ();
  creatures (FALSE);
}

boolean
probe_monster (int dir, int y, int x)
{
  /* Exact moria.obj proc_245fa: Perceive Power prayer */
  int steps;
  vtype out_val;

  for (steps = 0; steps < cur_width + cur_height; steps++)
    {
      if (!move_dir (dir, &y, &x) || !cave[y][x].fopen)
        {
          break;
        }
      if (cave[y][x].cptr > 0)
        {
          int mp = cave[y][x].cptr;
          int mid = m_list[mp].mptr;
          creature_type *c = &c_list[mid];
          int spd = m_list[mp].cspeed;

          sprintf (out_val, "Your mind touches the %s", c->name);
          msg_print (out_val);
          sprintf (out_val, "Level = %d   AC = %d   HP = %d", (int)c->level,
                   (int)c->ac, (int)m_list[mp].hp);
          msg_print (out_val);
          if (spd < 0)
            msg_print ("Moves very slowly.");
          else if (spd == 0)
            msg_print ("Moves slowly.");
          else if (spd == 1)
            msg_print ("Moves normally.");
          else if (spd == 2)
            msg_print ("Moves fast.");
          else
            msg_print ("Moves very fast.");

          if ((c->cdefense & 0x00008000UL) != 0UL)
            msg_print ("Creature is evil.");
          if ((c->cdefense & 0x00010000UL) != 0UL)
            msg_print ("Creature is undead.");
          if ((c->cdefense & 0x00020000UL) != 0UL)
            msg_print ("Creature hates cold.");
          if ((c->cdefense & 0x00040000UL) != 0UL)
            msg_print ("Creature hates fire.");
          if ((c->cdefense & 0x20000000UL) != 0UL)
            msg_print ("Creature is hurt by blue light.");
          if ((c->cdefense & 0x40000000UL) != 0UL)
            msg_print ("Creature is harmed by Stone-to-Mud spell.");
          if ((c->cmove & 0x00010000UL) != 0UL)
            msg_print ("Creature is invisible.");
          return TRUE;
        }
    }
  return FALSE;
}

boolean
destroy_area (int y, int x)
{
  int i, j;

  for (i = y - 6; i <= y + 6; i++)
    {
      for (j = x - 6; j <= x + 6; j++)
        {
          if (in_bounds (i, j) && !(i == y && j == x)
              && cave[i][j].fval != boundry_wall.ftval)
            {
              if (cave[i][j].cptr > 0)
                {
                  delete_monster (cave[i][j].cptr);
                }
              if (cave[i][j].tptr > 0 && t_list[cave[i][j].tptr].tval < 107)
                {
                  pusht (cave[i][j].tptr);
                  cave[i][j].tptr = 0;
                }
              cave[i][j].fval = (worlint)dopen_floor.ftval;
              cave[i][j].fchar = dopen_floor.ftchar;
              cave[i][j].fopen = TRUE;
            }
        }
    }
  prt_map ();
  msg_print ("There is a bright flash of light!");
  return TRUE;
}

boolean
dispel_creature (u32 cflag, int damage)
{
  /* Exact moria.obj proc_259de: py.misc.lev * 3 damage on panel_contains &&
   * cdis <= 20 */
  int i, nxt, dam;
  boolean hit = FALSE;
  vtype msg;

  (void)damage;
  dam = py.misc.lev * 3;
  i = muptr;
  while (i != 0)
    {
      nxt = m_list[i].nptr;
      if (panel_contains (m_list[i].fy, m_list[i].fx)
          && m_list[i].cdis <= MAX_SIGHT
          && (c_list[m_list[i].mptr].cdefense & cflag) != 0UL)
        {
          int mid = m_list[i].mptr;
          if (mon_take_hit (i, dam) > 0)
            {
              sprintf (msg, "The %s dissolves!", c_list[mid].name);
              msg_print (msg);
            }
          else
            {
              sprintf (msg, "The %s shudders.", c_list[mid].name);
              msg_print (msg);
            }
          hit = TRUE;
        }
      i = nxt;
    }
  return hit;
}

boolean
turn_undead (void)
{
  /* Exact moria.obj proc_25cf5: confuses visible undead instead of damaging */
  int i, nxt;
  boolean hit = FALSE;
  vtype msg;

  i = muptr;
  while (i != 0)
    {
      nxt = m_list[i].nptr;
      if (panel_contains (m_list[i].fy, m_list[i].fx) && m_list[i].ml
          && (c_list[m_list[i].mptr].cdefense & 0x00010000UL) != 0UL)
        {
          int mid = m_list[i].mptr;
          if (randint (5) == 1 || (int)c_list[mid].level < py.misc.lev + 1)
            {
              sprintf (msg, "The %s runs frantically!", c_list[mid].name);
              msg_print (msg);
              m_list[i].confused = TRUE;
            }
          else
            {
              sprintf (msg, "The %s is unaffected.", c_list[mid].name);
              msg_print (msg);
            }
          hit = TRUE;
        }
      i = nxt;
    }
  return hit;
}

boolean
recharge (int num)
{
  /* Exact moria.obj proc_24088: 1/8 chance to destroy wand/staff */
  int item_val;
  boolean redr = FALSE;

  if (!get_item (&item_val, "Recharge which item?", &redr, 1, inven_ctr))
    {
      if (redr)
        {
          draw_cave ();
        }
      return FALSE;
    }
  if (redr)
    {
      draw_cave ();
    }
  if (inventory[item_val].tval == 55 || inventory[item_val].tval == 65)
    {
      if (randint (8) == 1)
        {
          msg_print ("There is a bright flash of light...");
          inven_destroy (item_val);
        }
      else
        {
          char *p4;
          inventory[item_val].p1 += num;
          p4 = strstr (inventory[item_val].name, "(%P4");
          if (p4 != NULL && (p4 == inventory[item_val].name || *(p4 - 1) != '^')
              && strlen (inventory[item_val].name) + 1
                     < sizeof (inventory[item_val].name))
            {
              memmove (p4 + 1, p4, strlen (p4) + 1);
              *p4 = '^';
            }
        }
      return TRUE;
    }
  return TRUE;
}

boolean
aggravate_monster (int dis_affect)
{
  /* Exact moria.obj proc_233d2: wakes all monsters on level + 1/5 haste */
  int i;

  (void)dis_affect;
  for (i = muptr; i != 0; i = m_list[i].nptr)
    {
      m_list[i].csleep = 0;
      if (randint (5) == 1)
        {
          m_list[i].cspeed++;
        }
    }
  return TRUE;
}

boolean
trap_creation (void)
{
  /* Exact moria.obj proc_23412: includes player tile, deletes floor object,
   * hidden traps */
  int i, j;

  for (i = char_row - 1; i <= char_row + 1; i++)
    {
      for (j = char_col - 1; j <= char_col + 1; j++)
        {
          if (in_bounds (i, j) && cave[i][j].fopen)
            {
              if (cave[i][j].tptr != 0)
                {
                  pusht (cave[i][j].tptr);
                  cave[i][j].tptr = 0;
                }
              place_trap (i, j, 1, randint (MAX_TRAPA));
            }
        }
    }
  return TRUE;
}

boolean
door_creation (void)
{
  /* Exact moria.obj proc_234d7: deletes existing floor object */
  int i, j;

  for (i = char_row - 1; i <= char_row + 1; i++)
    {
      for (j = char_col - 1; j <= char_col + 1; j++)
        {
          if (in_bounds (i, j) && !(i == char_row && j == char_col)
              && cave[i][j].fopen)
            {
              int p;
              if (cave[i][j].tptr != 0)
                {
                  pusht (cave[i][j].tptr);
                  cave[i][j].tptr = 0;
                }
              popt (&p);
              cave[i][j].tptr = (worlint)p;
              t_list[p] = door_list[2];
              cave[i][j].fopen = FALSE;
              lite_spot (i, j);
            }
        }
    }
  return TRUE;
}

boolean
warding_glyph (void)
{
  int p;

  if (cave[char_row][char_col].tptr == 0)
    {
      popt (&p);
      cave[char_row][char_col].tptr = (worlint)p;
      t_list[p] = scare_monster;
      cave[char_row][char_col].fm = TRUE;
      lite_spot (char_row, char_col);
      return TRUE;
    }
  return FALSE;
}

boolean
create_food (void)
{
  /* Exact moria.obj proc_25974: replaces floor object with mush/food */
  int p;

  if (cave[char_row][char_col].tptr > 0)
    {
      pusht (cave[char_row][char_col].tptr);
      cave[char_row][char_col].tptr = 0;
    }
  popt (&p);
  cave[char_row][char_col].tptr = (worlint)p;
  t_list[p] = object_list[MAX_OBJECTS]; /* Ration of Food */
  lite_spot (char_row, char_col);
  return TRUE;
}

boolean
remove_curse (void)
{
  int i;
  boolean lifted = FALSE;

  for (i = EQUIP_WIELD; i <= EQUIP_OUTER; i++)
    {
      if (inventory[i].tval > 0 && (inventory[i].flags & 0x40000000UL) != 0UL)
        {
          inventory[i].flags &= ~0x40000000UL;
          lifted = TRUE;
        }
    }
  if (lifted)
    {
      msg_print ("You feel as if someone is watching over you.");
    }
  return lifted;
}

boolean
bless (int amount)
{
  py.flags.blessed += amount;
  calc_bonuses ();
  prt_ac ();
  return TRUE;
}

boolean
protect_evil (void)
{
  py.flags.protevil += randint (25) + 3 * py.misc.lev;
  return TRUE;
}

boolean
earthquake (void)
{
  /* Exact moria.obj proc_256f5: randint(12)==1, 3d8 monster dmg,
   * walls->corridors, floors->rock_wall3/2/1 */
  int i, j, r;

  for (i = char_row - 8; i <= char_row + 8; i++)
    {
      for (j = char_col - 8; j <= char_col + 8; j++)
        {
          if (in_bounds (i, j) && !(i == char_row && j == char_col)
              && cave[i][j].fval != boundry_wall.ftval && randint (12) == 1)
            {
              if (cave[i][j].tptr > 0)
                {
                  pusht (cave[i][j].tptr);
                  cave[i][j].tptr = 0;
                }
              if (cave[i][j].cptr > 0)
                {
                  mon_take_hit (cave[i][j].cptr, damroll ("3d8"));
                }
              if (!cave[i][j].fopen)
                {
                  cave[i][j].fval = (worlint)corr_floor1.ftval;
                  cave[i][j].fchar = corr_floor1.ftchar;
                  cave[i][j].fopen = TRUE;
                  cave[i][j].fm = FALSE;
                  cave[i][j].pl = FALSE;
                }
              else
                {
                  r = randint (10);
                  if (r <= 5)
                    {
                      cave[i][j].fval = (worlint)rock_wall3.ftval;
                      cave[i][j].fchar = rock_wall3.ftchar;
                    }
                  else if (r <= 8)
                    {
                      cave[i][j].fval = (worlint)rock_wall2.ftval;
                      cave[i][j].fchar = rock_wall2.ftchar;
                    }
                  else
                    {
                      cave[i][j].fval = (worlint)rock_wall1.ftval;
                      cave[i][j].fchar = rock_wall1.ftchar;
                    }
                  cave[i][j].fopen = FALSE;
                  cave[i][j].fm = FALSE;
                }
              lite_spot (i, j);
            }
        }
    }
  return TRUE;
}

boolean
genocide (void)
{
  /* Exact moria.obj proc_252ea: no HP cost in Moria 1.10 */
  char ch;
  int i, nxt;

  if (!get_com ("Which type of creature do wish exterminated?", &ch))
    {
      return TRUE;
    }
  i = muptr;
  while (i != 0)
    {
      nxt = m_list[i].nptr;
      if (c_list[m_list[i].mptr].cchar == ch)
        {
          delete_monster (i);
        }
      i = nxt;
    }
  return TRUE;
}

boolean
mass_genocide (void)
{
  /* Exact moria.obj proc_25285: cdis <= 20, no HP cost in Moria 1.10 */
  int i, nxt;
  boolean hit = FALSE;

  i = muptr;
  while (i != 0)
    {
      nxt = m_list[i].nptr;
      if (m_list[i].cdis <= MAX_SIGHT)
        {
          delete_monster (i);
          hit = TRUE;
        }
      i = nxt;
    }
  return hit;
}

boolean
mass_poly (void)
{
  /* Exact moria.obj proc_253aa: cdis < 20, deletes & re-places fresh monster
   */
  int i, nxt;
  boolean hit = FALSE;

  i = muptr;
  while (i != 0)
    {
      nxt = m_list[i].nptr;
      if (m_list[i].cdis < MAX_SIGHT)
        {
          int my = m_list[i].fy;
          int mx = m_list[i].fx;
          int nm = randint (m_level[30] > 0 ? m_level[30] : MAX_CREATURES)
                   + m_level[0];
          if (nm > MAX_CREATURES)
            nm = MAX_CREATURES;
          delete_monster (i);
          place_monster (my, mx, nm, FALSE);
          hit = TRUE;
        }
      i = nxt;
    }
  return hit;
}
