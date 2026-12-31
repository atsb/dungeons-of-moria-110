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
#include "types.h"
#include "externs.h"

void
ident_char (void)
{
  char ch;

  if (!get_com ("Enter character to be identified :", &ch))
    {
      return;
    }
  switch (ch)
    {
    case ' ':
      prt ("  - An open pit.", 1, 1);
      break;
    case '!':
      prt ("! - A potion.", 1, 1);
      break;
    case '"':
      prt ("\" - An amulet, periapt, or necklace.", 1, 1);
      break;
    case '#':
      prt ("# - A stone wall.", 1, 1);
      break;
    case '$':
      prt ("$ - Treasure.", 1, 1);
      break;
    case '%':
      prt ("% - Bussiness doorway.", 1, 1);
      break;
    case '&':
      prt ("& - Treasure chest.", 1, 1);
      break;
    case '\'':
      prt ("' - An open door.", 1, 1);
      break;
    case '(':
      prt ("( - Soft armor.", 1, 1);
      break;
    case ')':
      prt (") - A shield.", 1, 1);
      break;
    case '*':
      prt ("* - Gems.", 1, 1);
      break;
    case '+':
      prt ("+ - A closed door.", 1, 1);
      break;
    case ',':
      prt (", - Food.", 1, 1);
      break;
    case '-':
      prt ("- - A wand", 1, 1);
      break;
    case '.':
      prt (". - Floor.", 1, 1);
      break;
    case '/':
      prt ("/ - A pole weapon.", 1, 1);
      break;
    case '0':
      prt ("0 - Not used.", 1, 1);
      break;
    case '1':
      prt ("1 - Not used.", 1, 1);
      break;
    case '2':
      prt ("2 - Not used.", 1, 1);
      break;
    case '3':
      prt ("3 - Not used.", 1, 1);
      break;
    case '4':
      prt ("4 - Not used.", 1, 1);
      break;
    case '5':
      prt ("5 - Not used.", 1, 1);
      break;
    case '6':
      prt ("6 - Not used.", 1, 1);
      break;
    case '7':
      prt ("7 - Not used.", 1, 1);
      break;
    case '8':
      prt ("8 - Not used.", 1, 1);
      break;
    case '9':
      prt ("9 - Not used.", 1, 1);
      break;
    case ':':
      prt (": - Rubble.", 1, 1);
      break;
    case ';':
      prt ("; - A loose rock.", 1, 1);
      break;
    case '<':
      prt ("< - An up staircase.", 1, 1);
      break;
    case '=':
      prt ("= - A ring.", 1, 1);
      break;
    case '>':
      prt ("> - A down staircase.", 1, 1);
      break;
    case '?':
      prt ("? - A scroll.", 1, 1);
      break;
    case '@':
      prt (py.misc.name, 1, 1);
      break;
    case 'A':
      prt ("A - Giant Ant Lion.", 1, 1);
      break;
    case 'B':
      prt ("B - Giant Beetle.", 1, 1);
      break;
    case 'C':
      prt ("C - Gelentanious Cube.", 1, 1);
      break;
    case 'D':
      prt ("D - Dragon.", 1, 1);
      break;
    case 'E':
      prt ("E - Elemental.", 1, 1);
      break;
    case 'F':
      prt ("F - Giant Fly.", 1, 1);
      break;
    case 'G':
      prt ("G - Ghost.", 1, 1);
      break;
    case 'H':
      prt ("H - Hobgoblin.", 1, 1);
      break;
    case 'I':
      prt ("I - Invisible Stalker.", 1, 1);
      break;
    case 'J':
      prt ("J - Jelly.", 1, 1);
      break;
    case 'K':
      prt ("K - Not used.", 1, 1);
      break;
    case 'L':
      prt ("L - Lich.", 1, 1);
      break;
    case 'M':
      prt ("M - Mummy.", 1, 1);
      break;
    case 'N':
      prt ("N - Not used.", 1, 1);
      break;
    case 'O':
      prt ("O - Ooze.", 1, 1);
      break;
    case 'P':
      prt ("P - Giant humanoid.", 1, 1);
      break;
    case 'Q':
      prt ("Q - Not used.", 1, 1);
      break;
    case 'R':
      prt ("R - Not used.", 1, 1);
      break;
    case 'S':
      prt ("S - Giant Scorpion.", 1, 1);
      break;
    case 'T':
      prt ("T - Troll.", 1, 1);
      break;
    case 'U':
      prt ("U - Umber Hulk.", 1, 1);
      break;
    case 'V':
      prt ("V - Vampire.", 1, 1);
      break;
    case 'W':
      prt ("W - Giant Worm or Worm mass.", 1, 1);
      break;
    case 'X':
      prt ("X - Xorn.", 1, 1);
      break;
    case 'Y':
      prt ("Y - Yeti.", 1, 1);
      break;
    case 'Z':
      prt ("Z - Not used.", 1, 1);
      break;
    case '[':
      prt ("[ - Hard armor.", 1, 1);
      break;
    case '\\':
      prt ("\\ - A hafted weapon.", 1, 1);
      break;
    case ']':
      prt ("] - Misc. armor.", 1, 1);
      break;
    case '^':
      prt ("^ - A trap.", 1, 1);
      break;
    case '_':
      prt ("_ - A staff.", 1, 1);
      break;
    case '`':
      prt ("` - Not used.", 1, 1);
      break;
    case 'a':
      prt ("a - Giant Ant.", 1, 1);
      break;
    case 'b':
      prt ("b - Giant Bat.", 1, 1);
      break;
    case 'c':
      prt ("c - Giant Centipede.", 1, 1);
      break;
    case 'd':
      prt ("d - Not used.", 1, 1);
      break;
    case 'e':
      prt ("e - Floating Eye.", 1, 1);
      break;
    case 'f':
      prt ("f - Giant Frog", 1, 1);
      break;
    case 'g':
      prt ("g - Golem.", 1, 1);
      break;
    case 'h':
      prt ("h - Harpy.", 1, 1);
      break;
    case 'i':
      prt ("i - Icky Thing.", 1, 1);
      break;
    case 'j':
      prt ("j - Jackal.", 1, 1);
      break;
    case 'k':
      prt ("k - Kobold.", 1, 1);
      break;
    case 'l':
      prt ("l - Not used.", 1, 1);
      break;
    case 'm':
      prt ("m - Mold.", 1, 1);
      break;
    case 'n':
      prt ("n - Naga.", 1, 1);
      break;
    case 'o':
      prt ("o - Orc or Ogre.", 1, 1);
      break;
    case 'p':
      prt ("p - Person (Humanoid).", 1, 1);
      break;
    case 'q':
      prt ("q - Quasit.", 1, 1);
      break;
    case 'r':
      prt ("r - Rodent.", 1, 1);
      break;
    case 's':
      prt ("s - Skeleton.", 1, 1);
      break;
    case 't':
      prt ("t - Gaint tick.", 1, 1);
      break;
    case 'u':
      prt ("u - Not used.", 1, 1);
      break;
    case 'v':
      prt ("v - Not used.", 1, 1);
      break;
    case 'w':
      prt ("w - Wight or Wraith.", 1, 1);
      break;
    case 'x':
      prt ("x - Not used.", 1, 1);
      break;
    case 'y':
      prt ("y - Yeek.", 1, 1);
      break;
    case 'z':
      prt ("z - Zombie.", 1, 1);
      break;
    case '{':
      prt ("{ - Arrow, bolt, or bullet.", 1, 1);
      break;
    case '|':
      prt ("| - A sword or dagger.", 1, 1);
      break;
    case '}':
      prt ("} - Bow, crossbow, or sling.", 1, 1);
      break;
    case '~':
      prt ("~ - Miscellaneous item.", 1, 1);
      break;
    default:
      prt ("Not Used.", 1, 1);
      break;
    }
  msg_flag = TRUE;
}

void
moria_help (void)
{
  clear_screen (1, 1);
  put_buffer (
      "A       Abbreviations.        |  s        Search for hidden doors.", 1,
      1);
  put_buffer ("C       Display character.    |  t        Take off an item.", 2,
              1);
  put_buffer ("D <Dir> Disarm a trap/chest.  |  u        Use a staff.", 3, 1);
  put_buffer ("E       Eat some food.        |  v        Version and credits.",
              4, 1);
  put_buffer ("L       Current location.     |  w        Wear/Wield an item.",
              5, 1);
  put_buffer ("                              | ^Z        Save game and exit.",
              6, 1);
  put_buffer ("P       Print map.            | ^Y        Exit the game.", 7,
              1);
  put_buffer ("R       Rest for a period.    | ^R        Redraw the screen.",
              8, 1);
  put_buffer ("S       Search Mode.          | ^M        Repeat last message.",
              9, 1);
  put_buffer ("T <Dir> Tunnel.               |  1        Move down and left.",
              10, 1);
  put_buffer ("a       Aim and fire a wand.  |  2        Move down.", 11, 1);
  put_buffer ("b       Browse a book.        |  3        Move down and right.",
              12, 1);
  put_buffer ("c <Dir> Close a door.         |  4        Move left.", 13, 1);
  put_buffer ("d       Drop an item.         |  5        Wait a turn.", 14, 1);
  put_buffer ("e       Equipment list.       |  6        Move right.", 15, 1);
  put_buffer ("f       Fire/Throw an item.   |  7        Move up and left.",
              16, 1);
  put_buffer ("i       Inventory list.       |  8        Move up.", 17, 1);
  put_buffer ("l <Dir> Look given direction. |  9        Move up and right.",
              18, 1);
  put_buffer ("m       Cast a magic spell.   |  . <Dir>  Find in direction.",
              19, 1);
  put_buffer ("o       Open a door/chest.    |  >        Go down a staircase.",
              20, 1);
  put_buffer ("p       Read a prayer.        |  <        Go up a staircase.",
              21, 1);
  put_buffer ("q       Quaff a potion.       |  /        Identify object.", 22,
              1);
  put_buffer ("r       Read a scroll.        |  ?        Print this help.", 23,
              1);
  pause_line (24);
  draw_cave ();
}

void
abbreviations (void)
{
  clear_screen (1, 1);
  put_buffer ("RF  -  Resist Fire.", 1, 1);
  put_buffer ("RA  -  Resist Acid.", 2, 1);
  put_buffer ("RC  -  Resist Cold.", 3, 1);
  put_buffer ("RL  -  Resist Lightning.", 4, 1);
  put_buffer ("SD  -  Slay Dragon.", 5, 1);
  put_buffer ("SM  -  Slay Monster.", 6, 1);
  put_buffer ("SU  -  Slay Undead.", 7, 1);
  put_buffer ("SE  -  Slay Evil.", 8, 1);
  put_buffer ("FT  -  Flame Tongue.", 9, 1);
  put_buffer ("FB  -  Frost Brand.", 10, 1);
  put_buffer ("HA  -  Holy Avenger.", 11, 1);
  pause_line (24);
  draw_cave ();
}

void
wizard_help (void)
{
  clear_screen (1, 1);
  if (wizard2)
    {
      put_buffer ("^A - Remove Curse.", 1, 1);
      put_buffer ("^B - Cure all.", 2, 1);
      put_buffer ("^D - Down/Up n levels.", 3, 1);
      put_buffer ("^E - Change character.", 4, 1);
      put_buffer ("^F - Delete monsters.", 5, 1);
      put_buffer ("^G - Allocate treasures.", 6, 1);
      put_buffer ("^H - Wizard Help.", 7, 1);
      put_buffer ("^I - Identify.", 8, 1);
      put_buffer ("^J - Gain experience.", 9, 1);
      put_buffer ("^K - Summon monster.", 10, 1);
      put_buffer ("^L - Wizard light.", 11, 1);
      put_buffer ("^N - Print monster dictionary.", 12, 1);
      put_buffer ("^P - Wizard password on/off.", 13, 1);
      put_buffer ("^T - Teleport player.", 14, 1);
      put_buffer ("^V - Restore lost character.", 15, 1);
      put_buffer ("^W - Create any object *CAN CAUSE FATAL ERROR*", 16, 1);
    }
  else
    {
      put_buffer ("^A - Remove Curse.", 1, 1);
      put_buffer ("^B - Cure all.", 2, 1);
      put_buffer ("^D - Down/Up n levels.", 3, 1);
      put_buffer ("^H - Wizard Help.", 4, 1);
      put_buffer ("^I - Identify.", 5, 1);
      put_buffer ("^L - Wizard light.", 6, 1);
      put_buffer ("^N - Print monster dictionary.", 7, 1);
      put_buffer ("^P - Wizard password on/off.", 8, 1);
      put_buffer ("^T - Teleport player.", 9, 1);
      put_buffer ("^V - Restore lost character.", 10, 1);
    }
  pause_line (24);
  draw_cave ();
}
