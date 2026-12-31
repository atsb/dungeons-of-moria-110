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

typedef struct
{
  int y;
  int x;
} coord_rec;

static coord_rec doorstk[101];
static int doorptr;

static void
set_floor (int y, int x, floor_type fl)
{
  cave[y][x].fval = (worlint)fl.ftval;
  cave[y][x].fchar = fl.ftchar;
  cave[y][x].fopen = fl.ftopen;
}

static obj_set
make_set3 (int a, int b, int c)
{
  obj_set s;
  memset (&s, 0, sizeof (s));
  if (a >= 0)
    SET_ADD (s, a);
  if (b >= 0)
    SET_ADD (s, b);
  if (c >= 0)
    SET_ADD (s, c);
  return s;
}

static void
correct_dir (int *rdir, int *cdir, int y1, int x1, int y2, int x2)
{
  if (y1 < y2)
    *rdir = 1;
  else if (y1 == y2)
    *rdir = 0;
  else
    *rdir = -1;

  if (x1 < x2)
    *cdir = 1;
  else if (x1 == x2)
    *cdir = 0;
  else
    *cdir = -1;

  if (*rdir != 0 && *cdir != 0)
    {
      if (randint (2) == 1)
        {
          *rdir = 0;
        }
      else
        {
          *cdir = 0;
        }
    }
}

static void
rand_dir (int *rdir, int *cdir, int y1, int x1, int y2, int x2, int chance)
{
  switch (randint (chance))
    {
    case 1:
      *rdir = -1;
      *cdir = 0;
      break;
    case 2:
      *rdir = 1;
      *cdir = 0;
      break;
    case 3:
      *rdir = 0;
      *cdir = -1;
      break;
    case 4:
      *rdir = 0;
      *cdir = 1;
      break;
    default:
      correct_dir (rdir, cdir, y1, x1, y2, x2);
      break;
    }
}

static void
blank_cave (void)
{
  int i, j;

  for (i = 0; i <= MAX_HEIGHT; i++)
    {
      for (j = 0; j <= MAX_WIDTH; j++)
        {
          cave[i][j] = blank_floor;
        }
    }
  for (i = 1; i <= MAX_TALLOC; i++)
    {
      t_list[i] = blank_treasure;
    }
  for (i = 1; i <= MAX_MALLOC; i++)
    {
      m_list[i] = blank_monster;
    }
  tcptr = 0;
  muptr = 0;
  mfptr = 0;
  mon_tot_mult = 0;
}

static void
fill_cave (floor_type fill)
{
  int i, j;

  /* Exact moria.obj const_0x03070 = {0, 250} */
  for (i = 2; i <= cur_height - 1; i++)
    {
      for (j = 2; j <= cur_width - 1; j++)
        {
          if (cave[i][j].fval == 0 || cave[i][j].fval == 250)
            {
              set_floor (i, j, fill);
            }
        }
    }
}

static void
place_boundry (void)
{
  int i;

  for (i = 1; i <= cur_height; i++)
    {
      set_floor (i, 1, boundry_wall);
      set_floor (i, cur_width, boundry_wall);
    }
  for (i = 1; i <= cur_width; i++)
    {
      set_floor (1, i, boundry_wall);
      set_floor (cur_height, i, boundry_wall);
    }
}

static void
place_streamer (floor_type rock, int treas_chance)
{
  int y, x, dir, i, tx, ty;
  boolean flag;

  /* Exact moria.obj proc_1948c */
  y = randint (cur_height - 10) + 5;
  x = randint (cur_width - 32) + 16;
  do
    {
      dir = randint (9);
    }
  while (dir == 5);

  flag = FALSE;
  do
    {
      for (i = 1; i <= 5; i++)
        {
          ty = y + randint (5) - 3;
          tx = x + randint (5) - 3;
          if (in_bounds (ty, tx))
            {
              if (cave[ty][tx].fval == rock_wall1.ftval)
                {
                  set_floor (ty, tx, rock);
                  if (randint (treas_chance) == 1)
                    {
                      place_gold (ty, tx);
                    }
                }
            }
        }
      if (!move_dir (dir, &y, &x))
        {
          flag = TRUE;
        }
    }
  while (!flag);
}

static void
place_door (int y, int x)
{
  /* Exact moria.obj proc_0a0bd: sets corr_floor3 and matches adjacent door */
  int cur_pos, typ, adj_t = 0, adj_open = 0;

  if (!in_bounds (y, x) || cave[y][x].tptr != 0)
    {
      return;
    }
  popt (&cur_pos);
  cave[y][x].tptr = (worlint)cur_pos;
  set_floor (y, x, corr_floor3);

  if (y > 1 && cave[y - 1][x].fval == corr_floor3.ftval
      && cave[y - 1][x].tptr > 0)
    {
      adj_t = cave[y - 1][x].tptr;
      adj_open = cave[y - 1][x].fopen;
    }
  else if (y < cur_height && cave[y + 1][x].fval == corr_floor3.ftval
           && cave[y + 1][x].tptr > 0)
    {
      adj_t = cave[y + 1][x].tptr;
      adj_open = cave[y + 1][x].fopen;
    }
  else if (x > 1 && cave[y][x - 1].fval == corr_floor3.ftval
           && cave[y][x - 1].tptr > 0)
    {
      adj_t = cave[y][x - 1].tptr;
      adj_open = cave[y][x - 1].fopen;
    }
  else if (x < cur_width && cave[y][x + 1].fval == corr_floor3.ftval
           && cave[y][x + 1].tptr > 0)
    {
      adj_t = cave[y][x + 1].tptr;
      adj_open = cave[y][x + 1].fopen;
    }

  if (adj_t > 0)
    {
      t_list[cur_pos] = t_list[adj_t];
      cave[y][x].fopen = (boolean)adj_open;
    }
  else
    {
      typ = randint (3);
      if (typ == 1)
        {
          t_list[cur_pos] = door_list[1];
          cave[y][x].fopen = TRUE;
        }
      else if (typ == 2)
        {
          t_list[cur_pos] = door_list[2];
          cave[y][x].fopen = FALSE;
        }
      else
        {
          t_list[cur_pos] = door_list[3];
          cave[y][x].fopen = FALSE;
        }
    }
}

static void
build_room (int yval, int xval)
{
  int y_height, y_depth, x_left, x_right, i, j;
  int yc, xc;
  floor_type fl;

  /* Exact moria.obj proc_195a4 */
  fl = (randint (20) > dun_level + 1) ? lopen_floor : dopen_floor;
  yc = (yval - 1) * (quart_height * 2 + 1) + quart_height + 1;
  xc = (xval - 1) * (quart_width * 2 + 1) + quart_width + 1;

  y_height = yc - randint (4);
  y_depth = yc + randint (3);
  x_left = xc - randint (11);
  x_right = xc + randint (11);

  if (y_height < 2)
    y_height = 2;
  if (y_depth > cur_height - 1)
    y_depth = cur_height - 1;
  if (x_left < 2)
    x_left = 2;
  if (x_right > cur_width - 1)
    x_right = cur_width - 1;

  for (i = y_height; i <= y_depth; i++)
    {
      for (j = x_left; j <= x_right; j++)
        {
          set_floor (i, j, fl);
        }
    }
  for (i = y_height - 1; i <= y_depth + 1; i++)
    {
      set_floor (i, x_left - 1, rock_wall1);
      set_floor (i, x_right + 1, rock_wall1);
    }
  for (j = x_left; j <= x_right; j++)
    {
      set_floor (y_height - 1, j, rock_wall1);
      set_floor (y_depth + 1, j, rock_wall1);
    }
}

static void
build_tunnel (int row1, int col1, int row2, int col2)
{
  /* Exact moria.obj proc_1972d */
  static coord_rec tunstk[1001];
  static coord_rec wallstk[1001];
  int tunind, wallind, row_dir, col_dir, tmp_row, tmp_col;
  int i, j, k, fval, guard;
  boolean stop_flag;

  stop_flag = FALSE;
  tunind = 0;
  wallind = 0;
  correct_dir (&row_dir, &col_dir, row1, col1, row2, col2);

  guard = 0;
  do
    {
      guard++;
      if (guard > 5000)
        {
          break;
        }
      if (randint (100) > 70)
        {
          rand_dir (&row_dir, &col_dir, row1, col1, row2, col2, 40);
        }
      tmp_row = row1 + row_dir;
      tmp_col = col1 + col_dir;
      while (!in_bounds (tmp_row, tmp_col))
        {
          rand_dir (&row_dir, &col_dir, row1, col1, row2, col2, 40);
          tmp_row = row1 + row_dir;
          tmp_col = col1 + col_dir;
        }

      fval = cave[tmp_row][tmp_col].fval;
      if (SET_IN (wall_set, fval))
        {
          row1 = tmp_row;
          col1 = tmp_col;
          if (wallind < 1000)
            {
              wallind++;
            }
          wallstk[wallind].y = row1;
          wallstk[wallind].x = col1;
          for (i = row1 - 1; i <= row1 + 1; i++)
            {
              for (j = col1 - 1; j <= col1 + 1; j++)
                {
                  if (in_bounds (i, j) && SET_IN (wall_set, cave[i][j].fval))
                    {
                      cave[i][j].fval = 250;
                    }
                }
            }
        }
      else if (fval == corr_floor1.ftval)
        {
          row1 = tmp_row;
          col1 = tmp_col;
          if (doorptr < 100)
            {
              doorptr++;
            }
          doorstk[doorptr].y = row1;
          doorstk[doorptr].x = col1;
          if (randint (100) > 20)
            {
              stop_flag = TRUE;
            }
        }
      else if (fval == 0)
        {
          row1 = tmp_row;
          col1 = tmp_col;
          if (tunind < 1000)
            {
              tunind++;
            }
          tunstk[tunind].y = row1;
          tunstk[tunind].x = col1;
        }
      else if (fval != 250)
        {
          row1 = tmp_row;
          col1 = tmp_col;
        }
    }
  while (!(row1 == row2 && col1 == col2) && !stop_flag);

  for (k = 1; k <= tunind; k++)
    {
      set_floor (tunstk[k].y, tunstk[k].x, corr_floor1);
    }
  for (k = 1; k <= wallind; k++)
    {
      int wy = wallstk[k].y;
      int wx = wallstk[k].x;
      if (cave[wy][wx].fval == 250)
        {
          if (randint (100) < 40)
            {
              place_door (wy, wx);
            }
          else
            {
              set_floor (wy, wx, corr_floor2);
            }
        }
    }
}

static boolean
next_to_corridor (int y, int x)
{
  /* Exact moria.obj proc_19aac (const_0x03090 = {11, 12, 13}) */
  obj_set cset = make_set3 (11, 12, 13);

  if (!in_bounds (y - 1, x - 1) || !in_bounds (y + 1, x + 1))
    {
      return FALSE;
    }
  if (next_to8 (y, x, cset) > 2)
    {
      if (SET_IN (wall_set, cave[y - 1][x].fval)
          && SET_IN (wall_set, cave[y + 1][x].fval))
        {
          return TRUE;
        }
      if (SET_IN (wall_set, cave[y][x - 1].fval)
          && SET_IN (wall_set, cave[y][x + 1].fval))
        {
          return TRUE;
        }
    }
  return FALSE;
}

static void
try_door (int y, int x)
{
  /* Exact moria.obj proc_19a45 */
  if (!in_bounds (y, x))
    {
      return;
    }
  if (randint (100) > 25)
    {
      if (cave[y][x].fval == corr_floor1.ftval)
        {
          if (next_to_corridor (y, x))
            {
              place_door (y, x);
            }
        }
    }
}

static void
place_stairs (int typ, int num, int walls)
{
  /* Exact moria.obj proc_0a2b4: 9x9 window scan requiring next_to4 >= walls */
  int i, y1, x1, y2, x2, r, c, tries, cur_pos;
  boolean placed;

  for (i = 1; i <= num; i++)
    {
      placed = FALSE;
      tries = 0;
      do
        {
          y1 = randint (cur_height - 9);
          x1 = randint (cur_width - 9);
          y2 = y1 + 9;
          x2 = x1 + 9;
          for (r = y1; r < y2 && !placed; r++)
            {
              for (c = x1; c < x2 && !placed; c++)
                {
                  if (in_bounds (r, c) && SET_IN (floor_set, cave[r][c].fval)
                      && cave[r][c].fopen && cave[r][c].tptr == 0
                      && next_to4 (r, c, wall_set) >= walls)
                    {
                      placed = TRUE;
                      popt (&cur_pos);
                      cave[r][c].tptr = (worlint)cur_pos;
                      t_list[cur_pos] = (typ == 1) ? up_stair : down_stair;
                    }
                }
            }
          tries++;
        }
      while (!placed && tries <= 100);
    }
}

static void
new_spot (int *y, int *x)
{
  int tries, ty, tx;

  for (tries = 0; tries < 2000; tries++)
    {
      ty = randint (cur_height - 4) + 2;
      tx = randint (cur_width - 4) + 2;
      if ((cave[ty][tx].fval == dopen_floor.ftval
           || cave[ty][tx].fval == lopen_floor.ftval)
          && cave[ty][tx].fopen && cave[ty][tx].cptr == 0
          && cave[ty][tx].tptr == 0)
        {
          *y = ty;
          *x = tx;
          return;
        }
    }
  *y = cur_height / 2;
  *x = cur_width / 2;
  set_floor (*y, *x, lopen_floor);
}

static void
cave_gen (void)
{
  /* Exact moria.obj proc_19b7e */
  boolean room_map[7][7];
  int yloc[40], xloc[40];
  int row_rooms, col_rooms, k, i, j, n_rolls, j1, j2, ty, tx, lv;
  obj_set room_set, corr_only, room_corr_set;

  row_rooms = (cur_height / SCREEN_HEIGHT) * 2;
  col_rooms = (cur_width / SCREEN_WIDTH) * 2;
  for (i = 1; i <= row_rooms; i++)
    {
      for (j = 1; j <= col_rooms; j++)
        {
          room_map[i][j] = FALSE;
        }
    }
  n_rolls = randnor (40, 2);
  for (i = 1; i <= n_rolls; i++)
    {
      j2 = randint (col_rooms);
      j1 = randint (row_rooms);
      room_map[j1][j2] = TRUE;
    }

  k = 0;
  for (i = 1; i <= row_rooms; i++)
    {
      for (j = 1; j <= col_rooms; j++)
        {
          if (room_map[i][j])
            {
              k++;
              yloc[k] = (i - 1) * (quart_height * 2 + 1) + quart_height + 1;
              xloc[k] = (j - 1) * (quart_width * 2 + 1) + quart_width + 1;
              build_room (i, j);
            }
        }
    }
  if (k < 2)
    {
      build_room (2, 2);
      build_room (4, 4);
      yloc[1] = 17;
      xloc[1] = 50;
      yloc[2] = 39;
      xloc[2] = 116;
      k = 2;
    }

  for (i = 1; i <= k; i++)
    {
      j1 = randint (k);
      j2 = randint (k);
      ty = yloc[j1];
      tx = xloc[j1];
      yloc[j1] = yloc[j2];
      xloc[j1] = xloc[j2];
      yloc[j2] = ty;
      xloc[j2] = tx;
    }

  doorptr = 0;
  for (i = 1; i <= k - 1; i++)
    {
      build_tunnel (yloc[i + 1], xloc[i + 1], yloc[i], xloc[i]);
    }

  fill_cave (rock_wall1);
  for (i = 1; i <= 3; i++)
    {
      place_streamer (rock_wall2, 100);
    }
  for (i = 1; i <= 2; i++)
    {
      place_streamer (rock_wall3, 60);
    }
  place_boundry ();

  for (i = 1; i <= doorptr; i++)
    {
      try_door (doorstk[i].y, doorstk[i].x - 1);
      try_door (doorstk[i].y, doorstk[i].x + 1);
      try_door (doorstk[i].y - 1, doorstk[i].x);
      try_door (doorstk[i].y + 1, doorstk[i].x);
    }

  /* Exact moria.obj proc_19b7e: only down stairs placed (one-way descent in
   * Moria 1.10) */
  place_stairs (2, randint (2) + 1, 3);

  new_spot (&char_row, &char_col);

  /* Exact moria.obj const_0x030b0..0x03150 allocation calls */
  room_set = make_set3 (1, 2, -1);
  corr_only = make_set3 (11, -1, -1);
  room_corr_set = make_set3 (1, 2, 11);

  lv = (dun_level > 20) ? 21 : dun_level;
  alloc_monster (room_set, lv + 12 + randint (8), 0, TRUE);
  alloc_object (corr_only, 3, randint (lv));
  alloc_object (room_set, 5, randnor (10, 3));
  alloc_object (room_corr_set, 5, randnor (3, 3));
  alloc_object (room_corr_set, 4, randnor (4, 3));
  /* Exact moria.obj proc_19b7e -> proc_0a67e: 3 guaranteed survival items
   * (object_list[364..366]: Faded Identify, Faded Light, Ration of Food) */
  for (i = 1; i <= 3; i++)
    {
      int sy, sx, cur_pos;
      do
        {
          sy = randint (cur_height - 2) + 1;
          sx = randint (cur_width - 2) + 1;
        }
      while (!cave[sy][sx].fopen || cave[sy][sx].tptr != 0);
      popt (&cur_pos);
      cave[sy][sx].tptr = (worlint)cur_pos;
      t_list[cur_pos] = object_list[MAX_DUN_OBJ + i];
    }
  alloc_object (room_corr_set, 1, lv);

  get_panel (char_row, char_col);
  move_light (char_row, char_col, char_row, char_col);
  check_view ();
}

void
generate_cave (void)
{
  /* Exact moria.obj proc_191b5: re-seeds RNG on each new dungeon floor */
  seed = (u32)get_sys_time ();
  if (seed == 0UL)
    {
      seed = 1234567UL;
    }
  panel_row_min = 0;
  panel_row_max = 0;
  panel_col_min = 0;
  panel_col_max = 0;

  cur_height = MAX_HEIGHT;
  cur_width = MAX_WIDTH;
  max_panel_rows = (cur_height / SCREEN_HEIGHT) * 2 - 2;
  max_panel_cols = (cur_width / SCREEN_WIDTH) * 2 - 2;
  panel_row = 0;
  panel_col = 0;

  blank_cave ();
  cave_gen ();
}
