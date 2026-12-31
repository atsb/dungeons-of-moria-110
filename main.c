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

static vtype cmd_save_file = "";

void
cave_main (void)
{
  boolean gen_flag;
  boolean redr = FALSE;

  priv_switch (0);
  get_paths ();
  msg_line = 1;
  quart_height = 5;
  quart_width = 16;
  dun_level = 1;
  turn = 0;
  death = FALSE;

  init_channel ();
  seed = (u32)get_sys_time ();
  if (seed == 0UL)
    {
      seed = 1234567UL;
    }

  sort_objects ();
  init_m_level ();
  init_t_level ();
  init_passwords ();

  intro (cmd_save_file);

  if (cmd_save_file[0] != '\0')
    {
      gen_flag = get_char (cmd_save_file);
      display_char ();
      pause_line (24);
      magic_init (randes_seed);
    }
  else
    {
      int i;
      for (i = 1; i <= MAX_OBJECTS; i++)
        {
          object_ident[i] = FALSE;
        }
      create_character ();
      init_inventory ();
      if (class_list[py.misc.pclass].mspell)
        {
          learn_spell (&redr);
          calc_mana (int_adj ());
        }
      else if (class_list[py.misc.pclass].pspell)
        {
          learn_prayer ();
          calc_mana (wis_adj ());
        }
      py.misc.cmana = (float)py.misc.mana;
      randes_seed = seed;
      magic_init (seed);
      gen_flag = TRUE;
    }

  no_controlz ();
  clear_screen (1, 1);

  do
    {
      if (gen_flag)
        {
          generate_cave ();
        }
      dungeon ();
      gen_flag = TRUE;
    }
  while (!death);

  upon_death ();
}

int
main (int argc, char *argv[])
{
  int i;

  for (i = 1; i < argc; i++)
    {
      size_t cur_len = strlen (cmd_save_file);
      if (cur_len > 0 && cur_len + 1 < sizeof (cmd_save_file))
        {
          cmd_save_file[cur_len++] = ' ';
          cmd_save_file[cur_len] = '\0';
        }
      if (cur_len + 1 < sizeof (cmd_save_file))
        {
          strncat (cmd_save_file, argv[i],
                   sizeof (cmd_save_file) - cur_len - 1);
        }
    }

  py.flags.food = PLAYER_FOOD_FULL;
  cave_main ();
  exit_game ();
  return 0;
}
