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

static void
trim_eol (char *s)
{
  size_t n = strlen (s);
  while (n > 0 && (s[n - 1] == '\r' || s[n - 1] == '\n'))
    {
      s[--n] = '\0';
    }
}

void
intro (char *finam)
{
  FILE *fp;
  vtype line;
  boolean exit_flag = FALSE;
  int row, i;
  char *wiz_pos;
  static const char *day_tags[8]
      = { "", "SUN:", "MON:", "TUE:", "WED:", "THU:", "FRI:", "SAT:" };

  clear_screen (1, 1);

  /* 1. HOURS.DAT: read operating hours, or auto-create if missing */
  fp = fopen (MORIA_HOU, "r");
  if (fp != NULL)
    {
      while (fgets (line, sizeof (line), fp) != NULL)
        {
          trim_eol (line);
          if (strlen (line) > 3)
            {
              for (i = 1; i <= 7; i++)
                {
                  if (strncmp (line, day_tags[i], 4) == 0)
                    {
                      strncpy (days[i], line, sizeof (days[i]) - 1);
                      days[i][sizeof (days[i]) - 1] = '\0';
                      break;
                    }
                }
            }
        }
      fclose (fp);
    }
  else
    {
      fp = fopen (MORIA_HOU, "w");
      if (fp != NULL)
        {
          fprintf (fp, "    Moria operating hours are:\n");
          fprintf (fp, "    |    AM     |    PM     |\n");
          fprintf (fp, "    1         111         111\n");
          fprintf (fp, "    2123456789012123456789012\n");
          for (i = 1; i <= 7; i++)
            {
              fprintf (fp, "%s\n", days[i]);
            }
          fprintf (fp, "       (X=Open; .=Closed)\n");
          fclose (fp);
          printf ("Created %s\n", MORIA_HOU);
          exit_flag = TRUE;
        }
      else
        {
          exit_game ();
          printf ("Error in creating %s\n", MORIA_HOU);
          exit (1);
        }
    }

  /* 2. Check /WIZARD override and operating hours */
  if (!exit_flag)
    {
      if (finam != NULL)
        {
          wiz_pos = strstr (finam, "/WIZARD");
          if (wiz_pos != NULL)
            {
              if (check_pswd ())
                {
                  /* Strip /WIZARD and any surrounding spaces from finam */
                  memmove (wiz_pos, wiz_pos + 7, strlen (wiz_pos + 7) + 1);
                  while (finam[0] == ' ')
                    {
                      memmove (finam, finam + 1, strlen (finam));
                    }
                  trim_eol (finam);
                  while (strlen (finam) > 0
                         && finam[strlen (finam) - 1] == ' ')
                    {
                      finam[strlen (finam) - 1] = '\0';
                    }
                }
            }
        }

      if (!check_time () && !wizard1)
        {
          fp = fopen (MORIA_HOU, "r");
          if (fp != NULL)
            {
              row = 1;
              while (row <= 23 && fgets (line, sizeof (line), fp) != NULL)
                {
                  trim_eol (line);
                  put_buffer (line, row, 1);
                  row++;
                }
              fclose (fp);
            }
          pause_line (24);
          exit_game ();
          exit (0);
        }
    }

  /* 3. MORIA.DAT: display intro/news, or auto-create if missing */
  fp = fopen (MORIA_MOR, "r");
  if (fp != NULL)
    {
      if (!exit_flag)
        {
          row = 1;
          while (row <= 23 && fgets (line, sizeof (line), fp) != NULL)
            {
              trim_eol (line);
              put_buffer (line, row, 1);
              row++;
            }
          pause_line (24);
        }
      fclose (fp);
    }
  else
    {
      fp = fopen (MORIA_MOR, "w");
      if (fp != NULL)
        {
          fprintf (fp, "\t\t\t  *********************\n");
          fprintf (fp, "\t\t\t  **    Moria %4.2f   **\n",
                   (double)CUR_VERSION);
          fprintf (fp, "\t\t\t  *********************\n");
          fprintf (fp, " \n");
          fprintf (
              fp,
              "Programers : Robert Alan Koeneke / University of Oklahoma\n");
          fprintf (
              fp,
              "             Jimmey Wayne Todd   / University of Oklahoma\n");
          fprintf (fp, " \n");
          fprintf (fp, "Dungeon Master: This file may contain up to 23 "
                       "lines of news,\n");
          fprintf (fp, "for Moria players.\n");
          fclose (fp);
          printf ("Created %s\n", MORIA_MOR);
          exit_flag = TRUE;
        }
      else
        {
          exit_game ();
          printf ("Error in creating %s\n", MORIA_MOR);
          exit (1);
        }
    }

  /* 4. MASTER.DAT: auto-create if missing */
  fp = fopen (MORIA_MAS, "r");
  if (fp != NULL)
    {
      fclose (fp);
    }
  else
    {
      fp = fopen (MORIA_MAS, "w");
      if (fp != NULL)
        {
          fclose (fp);
          printf ("Created %s\n", MORIA_MAS);
          exit_flag = TRUE;
        }
      else
        {
          exit_game ();
          printf ("Error in creating %s\n", MORIA_MAS);
          exit (1);
        }
    }

  /* 5. TOPTWENTY.DAT: auto-create if missing */
  fp = fopen (MORIA_TOP, "r");
  if (fp != NULL)
    {
      fclose (fp);
    }
  else
    {
      fp = fopen (MORIA_TOP, "w");
      if (fp != NULL)
        {
          fclose (fp);
          printf ("Created %s\n", MORIA_TOP);
          exit_flag = TRUE;
        }
      else
        {
          exit_game ();
          printf ("Error in creating %s\n", MORIA_TOP);
          exit (1);
        }
    }

  /* 6. Exact moria.obj first-run installation notice */
  if (exit_flag)
    {
      exit_game ();
      printf ("Notice: System MORIA wizard should set the protection\n");
      printf ("        on  files  just created.  See INSTALL.HLP for\n");
      printf ("        help on setting protection on the files.\n");
      printf ("Notice: File HOURS.DAT may be edited to set operating\n");
      printf ("        hours for MORIA.\n");
      printf ("Notice: File MORIA.DAT may be edited to contain  news\n");
      printf ("        items, etc...\n");
      exit (0);
    }
}

void
print_map (void)
{
  FILE *fp;
  vtype fname, out_val;
  int r1, r2, c1, c2, y, x, sec_r, sec_c;

  put_buffer ("File name: ", 1, 1);
  if (!get_string (fname, 1, 12, 64) || fname[0] == '\0')
    {
      erase_line (1, 1);
      return;
    }
  fp = fopen (fname, "w");
  if (fp == NULL)
    {
      sprintf (out_val, "Error creating> %s", fname);
      msg_print (out_val);
      return;
    }
  prt ("Writing...", 1, 1);
  sec_r = 0;
  for (r1 = 1; r1 <= cur_height; r1 += 44)
    {
      sec_r++;
      r2 = r1 + 43;
      if (r2 > cur_height)
        {
          r2 = cur_height;
        }
      sec_c = 0;
      for (c1 = 1; c1 <= cur_width; c1 += 99)
        {
          sec_c++;
          c2 = c1 + 98;
          if (c2 > cur_width)
            {
              c2 = cur_width;
            }
          fprintf (fp, "\nSection[%d,%d];     Depth : %d (feet)\n\n", sec_r,
                   sec_c, dun_level * 50);
          fprintf (fp, "   ");
          for (x = c1; x <= c2; x++)
            {
              fprintf (fp, "%d", x / 100);
            }
          fputc ('\n', fp);
          fprintf (fp, "   ");
          for (x = c1; x <= c2; x++)
            {
              fprintf (fp, "%d", (x / 10) % 10);
            }
          fputc ('\n', fp);
          fprintf (fp, "   ");
          for (x = c1; x <= c2; x++)
            {
              fprintf (fp, "%d", x % 10);
            }
          fputc ('\n', fp);
          for (y = r1; y <= r2; y++)
            {
              fprintf (fp, "%2d ", y);
              for (x = c1; x <= c2; x++)
                {
                  if (cave[y][x].pl || cave[y][x].fm || cave[y][x].tl)
                    {
                      fputc (loc_symbol (y, x), fp);
                    }
                  else
                    {
                      fputc (' ', fp);
                    }
                }
              fputc ('\n', fp);
            }
        }
    }
  fclose (fp);
  prt ("Completed.", 1, 1);
}

void
file_character (void)
{
  static const char *eq_labels[10]
      = { ") You are wielding   : ", ") Worn on head       : ",
          ") Worn around neck   : ", ") Worn on body       : ",
          ") Worn on shield arm : ", ") Worn on hands      : ",
          ") Right ring finger  : ", ") Left  ring finger  : ",
          ") Worn on feet       : ", ") Worn about body    : " };
  FILE *fp;
  vtype fname, out_val, desc;
  stat_type s_str, s_int, s_wis, s_dex, s_con, s_chr;
  vtype l_fth, l_bth, l_srh, l_stl, l_fos, l_dis;
  int i, count;

  put_buffer ("File name: ", 1, 1);
  if (!get_string (fname, 1, 12, 64) || fname[0] == '\0')
    {
      erase_line (1, 1);
      return;
    }
  fp = fopen (fname, "w");
  if (fp == NULL)
    {
      sprintf (out_val, "Error creating> %s", fname);
      msg_print (out_val);
      return;
    }
  prt ("Writing character sheet...", 1, 1);
  cnv_stat (py.stat.cstr, s_str);
  cnv_stat (py.stat.cint, s_int);
  cnv_stat (py.stat.cwis, s_wis);
  cnv_stat (py.stat.cdex, s_dex);
  cnv_stat (py.stat.ccon, s_con);
  cnv_stat (py.stat.cchr, s_chr);
  fprintf (fp, "  Name  : %-24s  Age         : %4d     Strength     : %s\n",
           py.misc.name, py.misc.age, s_str);
  fprintf (fp, "  Race  : %-24s  Height      : %4d     Intelligence : %s\n",
           py.misc.race, py.misc.ht, s_int);
  fprintf (fp, "  Sex   : %-24s  Weight      : %4d     Wisdom       : %s\n",
           py.misc.sex, py.misc.wt, s_wis);
  fprintf (fp, "  Class : %-24s  Social Class: %4d     Dexterity    : %s\n",
           py.misc.tclass, py.misc.prace, s_dex);
  fprintf (fp, "  Title : %-24s                         Constitution : %s\n",
           py.misc.title, s_con);
  fprintf (
      fp,
      "                                                           Charisma     : %s\n",
      s_chr);
  fprintf (fp, "\n");
  fprintf (fp,
           "  + To Hit    : %4d     Level      : %6d     Max Hit Points : %5d\n",
           py.misc.ptohit, py.misc.lev, py.misc.mhp);
  fprintf (fp,
           "  + To Damage : %4d     Experience : %6d     Cur Hit Points : %5d\n",
           py.misc.ptodam, py.misc.exp, (int)py.misc.chp);
  fprintf (fp,
           "  + To AC     : %4d     Gold       : %6d     Max Mana       : %5d\n",
           py.misc.ptoac, py.misc.au, py.misc.mana);
  fprintf (fp,
           "    Total AC  : %4d                             Cur Mana       : %5d\n",
           py.misc.pac + py.misc.ptoac, (int)py.misc.cmana);
  fprintf (fp, "\n");
  likert (py.misc.bth + py.misc.lev * 2, 12, l_fth);
  likert (py.misc.bthb + py.misc.lev * 2, 12, l_bth);
  likert (py.misc.srh, 6, l_srh);
  likert (py.misc.stl, 1, l_stl);
  likert ((27 - py.misc.fos > 0) ? (27 - py.misc.fos) : 0, 3, l_fos);
  likert (py.misc.disarm + py.misc.lev, 8, l_dis);
  fprintf (fp, "            (Miscellaneous Abilities)\n");
  fprintf (fp, "  Fighting  : %-12s  Searching : %-12s\n", l_fth, l_srh);
  fprintf (fp, "  Bows/Throw: %-12s  Stealth   : %-12s\n", l_bth, l_stl);
  fprintf (fp, "  Perception: %-12s  Disarming : %-12s\n", l_fos, l_dis);
  fprintf (fp, "\n");
  fprintf (fp, "  [Character's Equipment List]\n");
  count = 0;
  for (i = 0; i < 10; i++)
    {
      if (inventory[EQUIP_WIELD + i].tval > 0)
        {
          objdes_item (desc, &inventory[EQUIP_WIELD + i], TRUE);
          fprintf (fp, "  %c%s%s\n", (char)('a' + count), eq_labels[i], desc);
          count++;
        }
    }
  if (count == 0)
    {
      fprintf (fp, "  Character has no equipment in use.\n");
    }
  fprintf (fp, "\n");
  fprintf (fp, "  [General Inventory List]\n");
  if (inven_ctr == 0)
    {
      fprintf (fp, "  Character has no objects in inventory.\n");
    }
  else
    {
      for (i = 1; i <= inven_ctr; i++)
        {
          objdes_item (desc, &inventory[i], TRUE);
          fprintf (fp, "  %c) %s\n", (char)('a' + i - 1), desc);
        }
    }
  fclose (fp);
  msg_print ("Completed.");
}
