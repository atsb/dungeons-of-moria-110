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
#include <time.h>
#include <curses.h>

#include "types.h"
#include "externs.h"

static int curses_active = FALSE;

void
priv_switch (int switch_val)
{
  (void)switch_val;
}

void
no_controlz (void)
{
  if (curses_active)
    {
      cbreak ();
      noecho ();
    }
}

void
controlz (void)
{
  if (curses_active)
    {
      nocbreak ();
      echo ();
    }
}

void
exit_game (void)
{
  if (curses_active)
    {
      curs_set (1);
      move (23, 0);
      refresh ();
      endwin ();
      curses_active = FALSE;
    }
  exit (0);
}

void
init_channel (void)
{
  if (!curses_active)
    {
      if (initscr () == NULL)
        {
          fprintf (stderr, "Channel could not be assigned <Status - 1>\n");
          exit (1);
        }
      cbreak ();
      noecho ();
      nonl ();
      intrflush (stdscr, FALSE);
      keypad (stdscr, TRUE);
      curs_set (0);
      clear ();
      refresh ();
      curses_active = TRUE;
      channel = 1;
    }
}

void
clear_screen (int row, int col)
{
  int i;

  for (i = 2; i <= 23; i++)
    {
      used_line[i] = FALSE;
    }
  if (curses_active)
    {
      if (row <= 1 && col <= 1)
        {
          erase ();
        }
      else
        {
          move (row - 1, col - 1);
          clrtobot ();
        }
      refresh ();
    }
}

void
erase_line (int row, int col)
{
  if (row >= 1 && row <= 24 && col >= 1 && col <= 80 && curses_active)
    {
      move (row - 1, col - 1);
      clrtoeol ();
      refresh ();
    }
}

void
bell (void)
{
  if (curses_active)
    {
      beep ();
    }
}

void
inkey (char *ch)
{
  int c;

  if (curses_active)
    {
      refresh ();
      c = getch ();
      if (c == ERR)
        {
          *ch = '\0';
        }
      else if (c == KEY_UP)
        {
          *ch = '8';
        }
      else if (c == KEY_DOWN)
        {
          *ch = '2';
        }
      else if (c == KEY_LEFT)
        {
          *ch = '4';
        }
      else if (c == KEY_RIGHT)
        {
          *ch = '6';
        }
      else if (c == KEY_HOME)
        {
          *ch = '7';
        }
      else if (c == KEY_PPAGE)
        {
          *ch = '9';
        }
      else if (c == KEY_END)
        {
          *ch = '1';
        }
      else if (c == KEY_NPAGE)
        {
          *ch = '3';
        }
      else if (c == KEY_BACKSPACE)
        {
          *ch = 8;
        }
      else if (c == KEY_ENTER)
        {
          *ch = '\r';
        }
      else
        {
          *ch = (char)(c & 0x7F);
        }
    }
  else
    {
      c = getchar ();
      *ch = (c == EOF) ? '\0' : (char)c;
    }
}

void
inkey_delay (char *ch)
{
  int c;

  if (curses_active)
    {
      halfdelay (1);
      c = getch ();
      cbreak ();
      *ch = (c == ERR) ? '\0' : (char)(c & 0x7F);
    }
  else
    {
      *ch = '\0';
    }
}

void
inkey_exit (char *ch)
{
  inkey (ch);
  if (*ch == 3 || *ch == 25 || *ch == 26)
    {
      exit_game ();
    }
}

void
print_ch (char ch, int row, int col)
{
  int r, c;

  /* Map viewport: rows 2..23 (0-based 1..22), cols 14..79 (0-based 13..78) */
  r = row - panel_row_min + 1;
  c = col - panel_col_min + 13;
  if (r >= 1 && r <= 22 && c >= 13 && c <= 78 && curses_active)
    {
      mvaddch (r, c, (chtype)(unsigned char)ch);
    }
}

void
prt (const char *str_buff, int row, int col)
{
  /* VMS prt: prints at (row, col) and clears to end of line */
  if (curses_active && str_buff != NULL && row >= 1 && row <= 24 && col >= 1
      && col <= 80)
    {
      move (row - 1, col - 1);
      clrtoeol ();
      addnstr (str_buff, 80 - (col - 1));
      refresh ();
    }
}

void
put_buffer (const char *out_str, int row, int col)
{
  /* VMS put_buffer: prints at (row, col) without clearing trailing columns */
  if (curses_active && out_str != NULL && row >= 1 && row <= 24 && col >= 1
      && col <= 80)
    {
      mvaddnstr (row - 1, col - 1, out_str, 80 - (col - 1));
      refresh ();
    }
}

void
msg_print (const char *str_buff)
{
  char ch;
  int old_len;

  if (str_buff == NULL)
    {
      return;
    }
  if (str_buff[0] == '\0')
    {
      msg_flag = FALSE;
      erase_line (msg_line, 1);
      return;
    }
  if (msg_flag)
    {
      old_len = (int)strlen (old_msg) + 1;
      if (old_len > 68)
        {
          old_len = 68;
        }
      put_buffer ("  -  more -", msg_line, old_len);
      do
        {
          inkey (&ch);
        }
      while (ch != ' ' && ch != 27 && ch != '\r' && ch != '\n');
    }
  prt (str_buff, msg_line, 1);
  strncpy (old_msg, str_buff, sizeof (old_msg) - 1);
  old_msg[sizeof (old_msg) - 1] = '\0';
  msg_flag = TRUE;
}

boolean
get_com (const char *prompt, char *command)
{
  if (prompt != NULL && prompt[0] != '\0')
    {
      prt (prompt, msg_line, 1);
    }
  inkey (command);
  erase_line (msg_line, 1);
  msg_flag = FALSE;
  if (*command == 27 || *command == '\0')
    {
      return FALSE;
    }
  return TRUE;
}

boolean
get_string (char *in_str, int row, int col, int slen)
{
  int pos;
  char ch;

  pos = 0;
  in_str[0] = '\0';
  if (curses_active)
    {
      curs_set (1);
    }
  for (;;)
    {
      if (curses_active)
        {
          move (row - 1, col - 1 + pos);
          refresh ();
        }
      inkey (&ch);
      if (ch == 27)
        {
          in_str[0] = '\0';
          if (curses_active)
            {
              curs_set (0);
            }
          return FALSE;
        }
      else if (ch == '\r' || ch == '\n')
        {
          in_str[pos] = '\0';
          if (curses_active)
            {
              curs_set (0);
            }
          return TRUE;
        }
      else if ((ch == 8 || ch == 127) && pos > 0)
        {
          pos--;
          in_str[pos] = '\0';
          if (curses_active)
            {
              mvaddch (row - 1, col - 1 + pos, ' ');
            }
        }
      else if (isprint ((unsigned char)ch) && pos < slen)
        {
          in_str[pos] = ch;
          if (curses_active)
            {
              mvaddch (row - 1, col - 1 + pos, (chtype)(unsigned char)ch);
            }
          pos++;
          in_str[pos] = '\0';
        }
    }
}

boolean
get_hex_val (int *hex_val, int row, int col)
{
  vtype buf;
  unsigned long val;

  if (!get_string (buf, row, col, 10))
    {
      return FALSE;
    }
  if (sscanf (buf, "%lx", &val) == 1)
    {
      *hex_val = (int)val;
      return TRUE;
    }
  return FALSE;
}

boolean
get_yes_no (const char *prompt)
{
  char ch;

  prt (prompt, msg_line, 1);
  for (;;)
    {
      inkey (&ch);
      if (ch == 'y' || ch == 'Y')
        {
          erase_line (msg_line, 1);
          msg_flag = FALSE;
          return TRUE;
        }
      if (ch == 'n' || ch == 'N' || ch == 27 || ch == ' ')
        {
          erase_line (msg_line, 1);
          msg_flag = FALSE;
          return FALSE;
        }
    }
}

void
pause_line (int prt_line)
{
  char ch;

  put_buffer ("[Press any key to continue]", prt_line, 24);
  inkey (&ch);
  erase_line (prt_line, 1);
}

void
get_paths (void)
{
  strcpy (MORIA_HOU, "HOURS.DAT");
  strcpy (MORIA_MOR, "MORIA.DAT");
  strcpy (MORIA_MAS, "MASTER.DAT");
  strcpy (MORIA_TOP, "TOPTWENTY.DAT");
}

int
get_sys_time (void)
{
  return (int)(time (NULL) & 0x7FFFFFFFL);
}

int
get_day (void)
{
  time_t now;
  struct tm *tm_ptr;

  now = time (NULL);
  tm_ptr = localtime (&now);
  return (tm_ptr != NULL) ? (tm_ptr->tm_wday + 1) : 1;
}

int
get_hour (void)
{
  time_t now;
  struct tm *tm_ptr;

  now = time (NULL);
  tm_ptr = localtime (&now);
  return (tm_ptr != NULL) ? tm_ptr->tm_hour : 12;
}
