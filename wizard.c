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
game_version (void)
{
  vtype out_val;

  clear_screen (1, 1);
  sprintf (out_val, "               Moria Version %3.2f",
           (double)(CUR_VERSION));
  prt (out_val, 1, 1);
  prt ("Version 0.1  : 03/25/83", 2, 1);
  prt ("Version 1.0  : ?", 3, 1);
  prt ("Modules :", 5, 1);
  prt ("          Dungeon Generator     - RAK", 6, 1);
  prt ("          Character Generator   - JWT", 7, 1);
  prt ("          Moria Game Module     - RAK", 8, 1);
  prt ("          Miscellanious         - RAK & JWT", 9, 1);
  prt ("Robert Alan Koeneke               Jimmey Wayne Todd Jr.", 12, 1);
  prt ("Student/University of Oklahoma    Student/OU", 13, 1);
  prt ("923 HALRAY", 14, 1);
  prt ("Norman, OK 73071", 15, 1);
  pause_line (24);
  draw_cave ();
}

void
wizard_light (void)
{
  int i, j;

  for (i = 1; i <= cur_height; i++)
    {
      for (j = 1; j <= cur_width; j++)
        {
          cave[i][j].pl = TRUE;
          if (cave[i][j].tptr > 0)
            {
              cave[i][j].fm = TRUE;
            }
        }
    }
  for (i = muptr; i != 0; i = m_list[i].nptr)
    {
      m_list[i].ml = TRUE;
    }
  prt_map ();
}

void
change_character (void)
{
  vtype out_val2;
  int val;

  prt ("(3 - 118) Strength     = ", 1, 1);
  if (get_string (out_val2, 1, 26, 10) && out_val2[0] != '\0')
    {
      val = atoi (out_val2);
      if (val >= 3 && val <= 118)
        {
          py.stat.str = val;
          py.stat.cstr = val;
        }
    }
  prt ("(3 - 118) Intelligence = ", 1, 1);
  if (get_string (out_val2, 1, 26, 10) && out_val2[0] != '\0')
    {
      val = atoi (out_val2);
      if (val >= 3 && val <= 118)
        {
          py.stat.intel = val;
          py.stat.cint = val;
        }
    }
  prt ("(3 - 118) Wisdom       = ", 1, 1);
  if (get_string (out_val2, 1, 26, 10) && out_val2[0] != '\0')
    {
      val = atoi (out_val2);
      if (val >= 3 && val <= 118)
        {
          py.stat.wis = val;
          py.stat.cwis = val;
        }
    }
  prt ("(3 - 118) Dexterity    = ", 1, 1);
  if (get_string (out_val2, 1, 26, 10) && out_val2[0] != '\0')
    {
      val = atoi (out_val2);
      if (val >= 3 && val <= 118)
        {
          py.stat.dex = val;
          py.stat.cdex = val;
        }
    }
  prt ("(3 - 118) Constitution = ", 1, 1);
  if (get_string (out_val2, 1, 26, 10) && out_val2[0] != '\0')
    {
      val = atoi (out_val2);
      if (val >= 3 && val <= 118)
        {
          py.stat.con = val;
          py.stat.ccon = val;
        }
    }
  prt ("(3 - 118) Charisma     = ", 1, 1);
  if (get_string (out_val2, 1, 26, 10) && out_val2[0] != '\0')
    {
      val = atoi (out_val2);
      if (val >= 3 && val <= 118)
        {
          py.stat.chr = val;
          py.stat.cchr = val;
        }
    }
  prt ("(1 - 99999) Hit points = ", 1, 1);
  if (get_string (out_val2, 1, 26, 10) && out_val2[0] != '\0')
    {
      val = atoi (out_val2);
      if (val >= 1 && val <= 99999)
        {
          py.misc.mhp = val;
          py.misc.chp = (float)val;
        }
    }
  prt ("(0 - 999) Mana         = ", 1, 1);
  if (get_string (out_val2, 1, 26, 10) && out_val2[0] != '\0')
    {
      val = atoi (out_val2);
      if (val >= 0 && val <= 999)
        {
          py.misc.mana = val;
          py.misc.cmana = (float)val;
        }
    }
  sprintf (out_val2, "Current=%d  (0-200) Searching = ", py.misc.srh);
  prt (out_val2, 1, 1);
  if (get_string (out_val2, 1, (int)strlen (out_val2) + 1, 10)
      && out_val2[0] != '\0')
    {
      val = atoi (out_val2);
      if (val >= 0 && val <= 200)
        {
          py.misc.srh = val;
        }
    }
  sprintf (out_val2, "Current=%d  (0-10) Stealth = ", py.misc.stl);
  prt (out_val2, 1, 1);
  if (get_string (out_val2, 1, (int)strlen (out_val2) + 1, 10)
      && out_val2[0] != '\0')
    {
      val = atoi (out_val2);
      if (val >= 0 && val <= 10)
        {
          py.misc.stl = val;
        }
    }
  sprintf (out_val2, "Current=%d  (0-200) Disarming = ", py.misc.disarm);
  prt (out_val2, 1, 1);
  if (get_string (out_val2, 1, (int)strlen (out_val2) + 1, 10)
      && out_val2[0] != '\0')
    {
      val = atoi (out_val2);
      if (val >= 0 && val <= 200)
        {
          py.misc.disarm = val;
        }
    }
  sprintf (out_val2, "Current=%d  (0-200) Base to hit = ", py.misc.bth);
  prt (out_val2, 1, 1);
  if (get_string (out_val2, 1, (int)strlen (out_val2) + 1, 10)
      && out_val2[0] != '\0')
    {
      val = atoi (out_val2);
      if (val >= 0 && val <= 200)
        {
          py.misc.bth = val;
        }
    }
  sprintf (out_val2, "Current=%d  (0-200) Bows/Throwing = ", py.misc.bthb);
  prt (out_val2, 1, 1);
  if (get_string (out_val2, 1, (int)strlen (out_val2) + 1, 10)
      && out_val2[0] != '\0')
    {
      val = atoi (out_val2);
      if (val >= 0 && val <= 200)
        {
          py.misc.bthb = val;
        }
    }
  erase_line (1, 1);
  calc_bonuses ();
  prt_stat_block ();
}

void
wizard_create (void)
{
  vtype buf;
  treasure_type item;
  char ch;

  msg_print ("Warning: This routine can cause fatal error.");
  item = blank_treasure;
  strcpy (item.name, "& Wizard Object!");
  item.tchar = '~';
  item.number = 1;

  prt ("Name   : ", 1, 1);
  if (get_string (buf, 1, 10, 40) && buf[0] != '\0')
    {
      strncpy (item.name, buf, sizeof (item.name) - 1);
      item.name[sizeof (item.name) - 1] = '\0';
    }
  prt ("Tval   : ", 1, 1);
  if (get_string (buf, 1, 10, 10) && buf[0] != '\0')
    {
      item.tval = atoi (buf);
    }
  prt ("Subval : ", 1, 1);
  if (get_string (buf, 1, 10, 10) && buf[0] != '\0')
    {
      item.subval = atoi (buf);
    }
  prt ("Weight : ", 1, 1);
  if (get_string (buf, 1, 10, 10) && buf[0] != '\0')
    {
      item.weight = atoi (buf);
    }
  prt ("Number : ", 1, 1);
  if (get_string (buf, 1, 10, 10) && buf[0] != '\0')
    {
      item.number = atoi (buf);
    }
  prt ("Damage : ", 1, 1);
  if (get_string (buf, 1, 10, 5) && buf[0] != '\0')
    {
      strncpy (item.damage, buf, sizeof (item.damage) - 1);
      item.damage[sizeof (item.damage) - 1] = '\0';
    }
  prt ("+To hit: ", 1, 1);
  if (get_string (buf, 1, 10, 10) && buf[0] != '\0')
    {
      item.tohit = atoi (buf);
    }
  prt ("+To dam: ", 1, 1);
  if (get_string (buf, 1, 10, 10) && buf[0] != '\0')
    {
      item.todam = atoi (buf);
    }
  prt ("AC     : ", 1, 1);
  if (get_string (buf, 1, 10, 10) && buf[0] != '\0')
    {
      item.ac = atoi (buf);
    }
  prt ("+To AC : ", 1, 1);
  if (get_string (buf, 1, 10, 10) && buf[0] != '\0')
    {
      item.toac = atoi (buf);
    }
  prt ("P1     : ", 1, 1);
  if (get_string (buf, 1, 10, 10) && buf[0] != '\0')
    {
      item.p1 = atoi (buf);
    }
  prt ("Flags (In HEX): ", 1, 1);
  {
    int flg = 0;
    if (get_hex_val (&flg, 1, 17))
      {
        item.flags = (u32)flg;
      }
  }
  if (get_com ("Allocate? (Y/N)", &ch) && (ch == 'y' || ch == 'Y'))
    {
      int p;
      popt (&p);
      t_list[p] = item;
      if (cave[char_row][char_col].tptr > 0)
        {
          pusht (cave[char_row][char_col].tptr);
        }
      cave[char_row][char_col].tptr = (worlint)p;
      lite_spot (char_row, char_col);
      msg_print ("Allocated...");
    }
  else
    {
      msg_print ("Aborted...");
    }
}
