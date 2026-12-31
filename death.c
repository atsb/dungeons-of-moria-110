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
#include <time.h>

#include "types.h"
#include "externs.h"

static void
pad_center (const char *src, char *dst, int width)
{
  int len, left, i;

  len = (int)strlen (src);
  if (len > width)
    {
      len = width;
    }
  left = (width - len) / 2;
  for (i = 0; i < width; i++)
    {
      dst[i] = ' ';
    }
  memcpy (dst + left, src, (size_t)len);
  dst[width] = '\0';
}

static void
top_twenty (void)
{
  typedef struct
  {
    int score;
    vtype line;
  } top_entry;
  FILE *fp;
  top_entry entries[25];
  int n_ent = 0, i, j, score, row;
  vtype line, lvl_str;
  const char *suf;

  /* Exact moria.obj total_points (0x0e1d9): exp + au + dun_level * 100 */
  score = py.misc.exp + py.misc.au + dun_level * 100;
  if (py.misc.lev == 1 || py.misc.lev == 21 || py.misc.lev == 31)
    {
      suf = "st level ";
    }
  else if (py.misc.lev == 2 || py.misc.lev == 22 || py.misc.lev == 32)
    {
      suf = "nd level ";
    }
  else if (py.misc.lev == 3 || py.misc.lev == 23 || py.misc.lev == 33)
    {
      suf = "rd level ";
    }
  else
    {
      suf = "th level ";
    }
  sprintf (lvl_str, "%d%s", py.misc.lev, suf);

  fp = fopen (MORIA_TOP, "r");
  if (fp != NULL)
    {
      while (n_ent < 20 && fgets (line, sizeof (line), fp) != NULL)
        {
          size_t n = strlen (line);
          int sc = 0;
          while (n > 0 && (line[n - 1] == '\r' || line[n - 1] == '\n'))
            {
              line[--n] = '\0';
            }
          if (n > 0)
            {
              sscanf (line + (n > 14 ? 14 : 0), "%d", &sc);
              entries[n_ent].score = sc;
              strcpy (entries[n_ent].line, line);
              n_ent++;
            }
        }
      fclose (fp);
    }

  if (!wizard1)
    {
      sprintf (entries[n_ent].line, "%-14.14s %7d  %s, a %s%s.", py.misc.name,
               score, py.misc.name, lvl_str, py.misc.tclass);
      entries[n_ent].score = score;
      n_ent++;
      /* Sort descending and keep top 20 (exact moria.obj top_twenty) */
      for (i = 0; i < n_ent - 1; i++)
        {
          for (j = i + 1; j < n_ent; j++)
            {
              if (entries[j].score > entries[i].score)
                {
                  top_entry tmp = entries[i];
                  entries[i] = entries[j];
                  entries[j] = tmp;
                }
            }
        }
      if (n_ent > 20)
        {
          n_ent = 20;
        }
      fp = fopen (MORIA_TOP, "w");
      if (fp != NULL)
        {
          for (i = 0; i < n_ent; i++)
            {
              fprintf (fp, "%s\n", entries[i].line);
            }
          fclose (fp);
        }
    }

  clear_screen (1, 1);
  prt ("Username       Points  Character that died.", 1, 1);
  for (i = 0, row = 2; i < n_ent && row <= 21; i++, row++)
    {
      prt (entries[i].line, row, 1);
    }
  pause_line (24);
}

void
upon_death (void)
{
  vtype out_val, out_val2, out_val3, out_val4;
  char c_name[32], c_title[32], c_class[32], c_lvl[32], c_exp[32], c_au[32],
      c_dep[32], c_kill[32], c_date[32];
  vtype line;
  time_t now;
  struct tm *tm_p;
  char date_buf[24];

  clear_screen (1, 1);
  sprintf (out_val, "Level : %d", py.misc.lev);
  sprintf (out_val2, "%d Exp", py.misc.exp);
  sprintf (out_val3, "%d Au", py.misc.au);
  sprintf (out_val4, "Died on Level : %d", dun_level);

  now = time (NULL);
  tm_p = localtime (&now);
  if (tm_p != NULL)
    {
      sprintf (date_buf, "%02d/%02d/%02d", tm_p->tm_mon + 1, tm_p->tm_mday,
               tm_p->tm_year % 100);
    }
  else
    {
      date_buf[0] = '\0';
    }

  pad_center (py.misc.name, c_name, 27);
  pad_center (py.misc.title, c_title, 27);
  pad_center (py.misc.tclass, c_class, 27);
  pad_center (out_val, c_lvl, 27);
  pad_center (out_val2, c_exp, 27);
  pad_center (out_val3, c_au, 27);
  pad_center (out_val4, c_dep, 27);
  pad_center (died_from, c_kill, 27);
  pad_center (date_buf, c_date, 11);

  /* Exact tombstone art verbatim from death.inc (print_tomb) */
  put_buffer ("               ___________________", 1, 10);
  put_buffer ("              /                   \\         ___", 2, 10);
  put_buffer ("             /                     \\ ___   /   \\      ___", 3,
              10);
  put_buffer ("            /          RIP          \\   \\  :   :     /   \\",
              4, 10);
  put_buffer ("           /                         \\  : _;,,,;_    :   :", 5,
              10);
  sprintf (line, "          /%s\\,;_          _;,,,;_", c_name);
  put_buffer (line, 6, 10);
  put_buffer ("         |             the             |   ___", 7, 10);
  sprintf (line, "         | %s |  /   \\", c_title);
  put_buffer (line, 8, 10);
  put_buffer ("         |                             |  :   :", 9, 10);
  sprintf (line, "         | %s | _;,,,;_   ____", c_class);
  put_buffer (line, 10, 10);
  sprintf (line, "         | %s |          /    \\", c_lvl);
  put_buffer (line, 11, 10);
  sprintf (line, "         | %s |          :    :", c_exp);
  put_buffer (line, 12, 10);
  sprintf (line, "         | %s |          :    :", c_au);
  put_buffer (line, 13, 10);
  sprintf (line, "         | %s |         _;,,,,;_", c_dep);
  put_buffer (line, 14, 10);
  put_buffer ("         |          killed by          |", 15, 10);
  sprintf (line, "         | %s |", c_kill);
  put_buffer (line, 16, 10);
  sprintf (line, "         |         %s         |", c_date);
  put_buffer (line, 17, 10);
  put_buffer ("        *|   *    *    *    *   *      | *", 18, 10);
  put_buffer ("________)/\\\\_)_/__(\\/__(//_\\)/_\\//__\\/_|_)_______", 19,
              10);

  pause_line (24);
  top_twenty ();
}
