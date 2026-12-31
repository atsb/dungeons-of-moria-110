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

static vtype scroll_titles[64];

static void
shuffle_table_atype (atype *arr, int n)
{
  int i, j;
  atype tmp;

  for (i = 1; i <= n; i++)
    {
      j = randint (n);
      strcpy (tmp, arr[i]);
      strcpy (arr[i], arr[j]);
      strcpy (arr[j], tmp);
    }
}

void
title_string (char *out_str)
{
  int i, n;

  out_str[0] = '\0';
  n = randint (3) + 1;
  for (i = 0; i < n; i++)
    {
      if (i > 0)
        {
          strcat (out_str, " ");
        }
      strcat (out_str, syllables[randint (MAX_SYLLABLES)]);
    }
}

void
magic_init (u32 rseed)
{
  u32 saved_seed;
  int i;

  saved_seed = seed;
  seed = rseed;

  shuffle_table_atype (colors, MAX_COLORS);
  shuffle_table_atype (mushrooms, MAX_MUSH);
  shuffle_table_atype (woods, MAX_WOODS);
  shuffle_table_atype (metals, MAX_METALS);
  shuffle_table_atype (rocks, MAX_ROCKS);
  shuffle_table_atype (amulets, MAX_AMULETS);

  for (i = 0; i < 64; i++)
    {
      title_string (scroll_titles[i]);
    }

  seed = saved_seed;
}

static const char *
flavor_for_code (char code, const treasure_type *item)
{
  int s = item->subval;
  if (s < 1)
    {
      s = 1;
    }
  switch (code)
    {
    case 'C':
      return colors[((s - 1) % MAX_COLORS) + 1];
    case 'W':
      return woods[((s - 1) % MAX_WOODS) + 1];
    case 'R':
      return rocks[((s - 1) % MAX_ROCKS) + 1];
    case 'A':
      return amulets[((s - 1) % MAX_AMULETS) + 1];
    case 'T':
      return scroll_titles[(s - 1) & 63];
    case 'M':
      if (item->tval == 65)
        {
          return metals[((s - 1) % MAX_METALS) + 1];
        }
      return mushrooms[((s - 1) % MAX_MUSH) + 1];
    default:
      return "";
    }
}

static boolean
is_identified (const treasure_type *item)
{
  int i;

  if (strchr (item->name, '|') == NULL)
    {
      return TRUE;
    }
  for (i = 1; i <= MAX_OBJECTS; i++)
    {
      if (object_list[i].tval == item->tval
          && object_list[i].subval == item->subval)
        {
          return object_ident[i];
        }
    }
  return FALSE;
}

static void
append_str (char *dst, size_t cap, const char *src)
{
  size_t len = strlen (dst);
  size_t rem = (cap > len + 1) ? (cap - len - 1) : 0;

  if (rem > 0 && src != NULL)
    {
      strncat (dst, src, rem);
    }
}

void
objdes_item (char *out_val, const treasure_type *item, boolean pref)
{
  vtype raw, numbuf;
  const char *p;
  boolean known, show_plus;
  char tmp[2];

  if (item == NULL || item->tval == 0)
    {
      strcpy (out_val, "Nothing.");
      return;
    }

  known = is_identified (item);
  show_plus = (strchr (item->name, '^') == NULL) ? TRUE : FALSE;

  raw[0] = '\0';
  p = item->name;
  while (*p != '\0')
    {
      if (*p == '&')
        {
          p++;
          if (*p == ' ')
            {
              p++;
            }
          continue;
        }
      if (*p == '~')
        {
          if (item->number != 1)
            {
              append_str (raw, sizeof (raw), "s");
            }
          p++;
          continue;
        }
      if (*p == '|')
        {
          if (!known)
            {
              p++;
              while (*p != '\0' && *p != '(' && *p != '^')
                {
                  p++;
                }
              continue;
            }
          p++;
          continue;
        }
      if (*p == '^')
        {
          if (!show_plus)
            {
              break;
            }
          p++;
          continue;
        }
      if (*p == '%' && *(p + 1) != '\0')
        {
          char code = *(p + 1);
          if (code == 'M' || code == 'C' || code == 'W' || code == 'R'
              || code == 'A')
            {
              append_str (raw, sizeof (raw), flavor_for_code (code, item));
              p += 2;
              continue;
            }
          else if (code == 'T')
            {
              append_str (raw, sizeof (raw), "\"");
              append_str (raw, sizeof (raw), flavor_for_code ('T', item));
              append_str (raw, sizeof (raw), "\"");
              p += 2;
              continue;
            }
          else if (code == 'P' && *(p + 2) != '\0')
            {
              char sub = *(p + 2);
              numbuf[0] = '\0';
              if (sub == '0' || sub == '1')
                {
                  sprintf (numbuf, "%d", item->p1);
                }
              else if (sub == '2')
                {
                  sprintf (numbuf, "%+d", item->tohit);
                }
              else if (sub == '3')
                {
                  sprintf (numbuf, "%+d", item->todam);
                }
              else if (sub == '4')
                {
                  sprintf (numbuf, "%d,%+d", item->ac, item->toac);
                }
              else if (sub == '5')
                {
                  sprintf (numbuf, "%+d", item->toac);
                }
              else if (sub == '6')
                {
                  sprintf (numbuf, "%s", item->damage);
                }
              append_str (raw, sizeof (raw), numbuf);
              p += 3;
              continue;
            }
        }
      tmp[0] = *p;
      tmp[1] = '\0';
      append_str (raw, sizeof (raw), tmp);
      p++;
    }

  while (strlen (raw) > 0 && raw[strlen (raw) - 1] == ' ')
    {
      raw[strlen (raw) - 1] = '\0';
    }

  if (!pref)
    {
      strncpy (out_val, raw, 80);
      out_val[80] = '\0';
      return;
    }

  if (item->tval == 100)
    {
      sprintf (out_val, "%d gold pieces worth of %.50s", item->cost, raw);
    }
  else if (item->number == 0)
    {
      strncpy (out_val, raw, 80);
      out_val[80] = '\0';
    }
  else if (item->number > 1)
    {
      sprintf (out_val, "%d %.72s", item->number, raw);
    }
  else
    {
      char first = (char)tolower ((unsigned char)raw[0]);
      const char *art = (first == 'a' || first == 'e' || first == 'i'
                         || first == 'o' || first == 'u')
                            ? "an "
                            : "a ";
      sprintf (out_val, "%s%.74s", art, raw);
    }
}

void
objdes (char *out_val, int ptr, boolean pref)
{
  if (ptr >= 1 && ptr <= MAX_TALLOC)
    {
      objdes_item (out_val, &t_list[ptr], pref);
    }
  else
    {
      strcpy (out_val, "Nothing.");
    }
}

void
identify (int tval, int subval)
{
  int i;

  for (i = 1; i <= MAX_OBJECTS; i++)
    {
      if (object_list[i].tval == tval && object_list[i].subval == subval)
        {
          object_ident[i] = TRUE;
        }
    }
}

void
known1 (char *object_str)
{
  char *p;

  p = strchr (object_str, '|');
  if (p != NULL)
    {
      memmove (p, p + 1, strlen (p));
    }
}

void
known2 (char *object_str)
{
  char *p;

  p = strchr (object_str, '^');
  if (p != NULL)
    {
      memmove (p, p + 1, strlen (p));
    }
}

void
unmagic_name (char *object_str)
{
  char *p;

  p = strchr (object_str, '|');
  if (p != NULL)
    {
      *p = '\0';
    }
}

static void
append_ego (treasure_type *t, const char *suffix)
{
  append_str (t->name, sizeof (t->name), suffix);
}

void
magic_treasure (int x, int level)
{
  /* Exact moria.obj proc_08847 */
  treasure_type *t;
  int chance, special, tmp;

  (void)level;
  if (x < 1 || x > MAX_TALLOC)
    {
      return;
    }
  t = &t_list[x];
  chance = dun_level + 12;
  if (chance > 50)
    {
      chance = 50;
    }
  special = dun_level + 24;
  if (special > 75)
    {
      special = 75;
    }

  switch (t->tval)
    {
    case 34:
    case 35:
    case 36: /* Shields, hard armor, soft armor */
      if (randint (100) < chance)
        {
          do
            {
              t->toac++;
              t->cost *= 2;
            }
          while (randint (120) <= special);
          /* Exact moria.obj 08936 quirk: stray Pascal ';' consumes 1 RNG call */
          (void)randint (200);
          switch (randint (9))
            {
            case 1:
              t->flags |= 0x00100000UL;
              append_ego (t, " (RA)");
              t->cost *= 2;
              break;
            case 2:
            case 3:
              t->flags |= 0x00080000UL;
              append_ego (t, " (RF)");
              t->cost = (int)((double)t->cost * 1.5);
              break;
            case 4:
            case 5:
            case 6:
              t->flags |= 0x00200000UL;
              append_ego (t, " (RC)");
              /* Exact moria.obj 08a0f quirk: cost *= trunc(1.2) == 1 */
              break;
            case 7:
            case 8:
            case 9:
              t->flags |= 0x02000000UL;
              append_ego (t, " (RL)");
              /* Exact moria.obj 08a4d quirk: cost *= trunc(1.2) == 1 */
              break;
            default:
              break;
            }
        }
      else if (randint (120) < chance)
        {
          do
            {
              t->toac--;
              t->cost = 0;
            }
          while (randint (100) <= special);
          t->flags |= 0x40000000UL;
        }
      break;

    case 21:
    case 22:
    case 23: /* Hafted, polearms, swords/daggers */
      if (randint (100) < chance)
        {
          do
            {
              if (randint (100) < 40)
                {
                  t->tohit++;
                  t->cost = (int)((double)t->cost * 1.8);
                }
              else
                {
                  t->todam++;
                  t->cost = (int)((double)t->cost * 1.4);
                }
            }
          while (randint (100) <= special);
          if (randint (200) < special)
            {
              tmp = randint (23);
              if (tmp == 1)
                {
                  t->flags |= 0x01418001UL;
                  t->tohit = t->tohit * 2 + 2;
                  t->todam = t->todam * 2 + 2;
                  t->p1 = randint (6);
                  append_ego (t, " (HA)");
                  t->cost *= 100;
                }
              else if (tmp <= 3)
                {
                  t->flags |= 0x01004000UL;
                  t->tohit += 2;
                  t->todam = t->todam * 2 + 1;
                  append_ego (t, " (SM)");
                  t->cost *= 60;
                }
              else if (tmp <= 6)
                {
                  t->flags |= 0x00002000UL;
                  t->tohit += 2;
                  t->todam += 2;
                  append_ego (t, " (SD)");
                  t->cost *= 30;
                }
              else if (tmp <= 10)
                {
                  t->flags |= 0x00008000UL;
                  t->tohit += 1;
                  t->todam += 2;
                  append_ego (t, " (SE)");
                  t->cost *= 18;
                }
              else if (tmp <= 14)
                {
                  t->flags |= 0x00010000UL;
                  t->tohit += 1;
                  t->todam += 1;
                  append_ego (t, " (SU)");
                  t->cost *= 12;
                }
              else if (tmp <= 18)
                {
                  t->flags |= 0x00040000UL;
                  t->todam += 2;
                  append_ego (t, " (FT)");
                  t->cost *= 8;
                }
              else
                {
                  t->flags |= 0x00020000UL;
                  t->todam += 1;
                  append_ego (t, " (FB)");
                  t->cost *= 5;
                }
            }
        }
      else if (randint (120) < chance)
        {
          do
            {
              if (randint (100) < 51)
                {
                  t->tohit--;
                }
              else
                {
                  t->todam--;
                }
            }
          while (randint (100) <= special);
          t->flags |= 0x40000000UL;
          t->cost = 0;
        }
      break;

    case 20: /* Bows */
      if (randint (100) < chance)
        {
          do
            {
              t->tohit++;
              t->cost *= 2;
            }
          while (randint (100) <= special);
        }
      else if (randint (120) < chance)
        {
          do
            {
              t->tohit--;
            }
          while (randint (100) <= special);
          t->flags |= 0x40000000UL;
          t->cost = 0;
        }
      break;

    case 25: /* Picks / Diggers */
      if (randint (100) < chance)
        {
          if (randint (2) == 1)
            {
              do
                {
                  t->p1++;
                  t->cost += 1000;
                }
              while (randint (110) <= special);
            }
          else
            {
              do
                {
                  t->p1--;
                  t->cost = 0;
                }
              while (randint (110) <= special);
            }
        }
      break;

    case 31: /* Gloves */
      if (t->p1 == 0)
        {
          if (randint (100) < chance)
            {
              do
                {
                  t->toac++;
                  t->cost *= 2;
                }
              while (randint (110) <= special);
            }
          else if (randint (120) < chance)
            {
              do
                {
                  t->toac--;
                }
              while (randint (110) <= special);
              t->flags |= 0x40000000UL;
              t->cost = 0;
            }
        }
      break;

    case 30: /* Boots */
      if (randint (100) < chance)
        {
          do
            {
              t->toac++;
              t->cost *= 2;
            }
          while (randint (100) <= special);
          if (randint (200) < special)
            {
              tmp = randint (25);
              if (tmp == 1)
                {
                  t->flags |= 0x00001000UL;
                  append_ego (t, "^ (Speed)");
                  t->p1 = 1;
                  t->cost += 100000;
                }
              else if (tmp <= 8)
                {
                  t->flags |= 0x00000100UL;
                  append_ego (t, "^ (Stealth)");
                  t->cost += 10000;
                }
              else
                {
                  t->flags |= 0x04000000UL;
                  append_ego (t, "^ (Slow decent)");
                  t->cost += 1000;
                }
            }
        }
      else if (randint (220) < special)
        {
          tmp = randint (3);
          if (tmp == 1)
            {
              t->flags |= 0x40001000UL;
              append_ego (t, "^ (Slowness)");
              t->p1 = -1;
            }
          else if (tmp == 2)
            {
              t->flags |= 0x40000200UL;
              append_ego (t, "^ (Noise)");
            }
          else
            {
              t->flags |= 0x40000000UL;
              append_ego (t, "^ (Great mass)");
              t->ac = -1;
              t->weight *= 3;
            }
          t->cost = 0;
        }
      break;

    case 33: /* Helms & Crowns (exact moria.obj proc_08847) */
      if (randint (100) < chance)
        {
          do
            {
              t->toac++;
              t->cost *= 2;
            }
          while (randint (110) <= special);
          if (randint (200) < special)
            {
              if (t->subval <= 5)
                {
                  if (randint (2) == 1)
                    {
                      t->p1 = 1;
                      t->flags |= 0x00000008UL;
                      append_ego (t, "^ of Intelligence");
                      t->cost *= 5;
                    }
                  else
                    {
                      t->p1 = 1;
                      t->flags |= 0x00000010UL;
                      append_ego (t, "^ of Wisdom");
                      t->cost *= 5;
                    }
                }
              else
                {
                  switch (randint (6))
                    {
                    case 1:
                      t->p1 = 1;
                      t->flags |= 0x00800007UL;
                      append_ego (t, "^ of Might");
                      t->cost *= 10;
                      break;
                    case 2:
                      t->p1 = 1;
                      t->flags |= 0x00000030UL;
                      append_ego (t, "^ of Lordliness");
                      t->cost *= 5;
                      break;
                    case 3:
                      t->p1 = 1;
                      t->flags |= 0x01380008UL;
                      append_ego (t, "^ of the Magi");
                      t->cost *= 10;
                      break;
                    case 4:
                      t->p1 = 3;
                      t->flags |= 0x00000020UL;
                      append_ego (t, "^ of Beauty");
                      t->cost *= 3;
                      break;
                    case 5:
                      t->p1 = 5;
                      t->flags |= 0x01000040UL;
                      append_ego (t, "^ of Seeing");
                      t->cost *= 4;
                      break;
                    default:
                      t->flags |= 0x00000800UL;
                      append_ego (t, "^ of Regeneration");
                      t->cost *= 10;
                      break;
                    }
                }
            }
        }
      else if (randint (120) < chance)
        {
          do
            {
              t->toac--;
            }
          while (randint (110) <= special);
          t->flags |= 0x40000000UL;
          t->cost = 0;
          if (randint (200) < special)
            {
              switch (randint (7))
                {
                case 1:
                  t->p1 = -1;
                  t->flags |= 0x00000008UL;
                  append_ego (t, "^ of Stupidity");
                  break;
                case 2:
                  t->p1 = -1;
                  t->flags |= 0x00000010UL;
                  append_ego (t, "^ of Dullness");
                  break;
                case 3:
                  t->flags |= 0x08000000UL;
                  append_ego (t, "^ of Blindness");
                  break;
                case 4:
                  t->flags |= 0x10000000UL;
                  append_ego (t, "^ of Timidness");
                  break;
                case 5:
                  t->p1 = -2;
                  t->flags |= 0x00000001UL;
                  append_ego (t, "^ of Weakness");
                  break;
                case 6:
                  t->flags |= 0x00000400UL;
                  append_ego (t, "^ of Teleportation");
                  break;
                default:
                  t->p1 = -2;
                  t->flags |= 0x00000020UL;
                  append_ego (t, "^ of Ugliness");
                  break;
                }
            }
        }
      /* Shared post-loop p1 scaling (moria.obj 09496..094b5) */
      {
        int base_p1 = t->p1;
        while (randint (100) < special)
          {
            t->p1 += base_p1;
            t->cost *= 2;
          }
      }
      break;

    case 32: /* Cloaks */
      if (t->subval == 4)
        {
          if (randint (100) < 40)
            {
              do
                {
                  t->p1--;
                }
              while (randint (100) <= special);
              t->flags |= 0x40000000UL;
              t->cost = 0;
            }
          else
            {
              do
                {
                  t->p1++;
                  t->cost *= 2;
                }
              while (randint (100) <= special);
            }
        }
      break;

    case 45: /* Rings (exact moria.obj proc_08847) */
      if (t->subval >= 1 && t->subval <= 6)
        {
          if (randint (100) < 40)
            {
              do
                {
                  t->p1--;
                }
              while (randint (100) <= special);
              t->flags |= 0x40000000UL;
              t->cost = 0;
            }
          else
            {
              do
                {
                  t->p1++;
                  t->cost *= 2;
                }
              while (randint (100) <= special);
            }
        }
      else if (t->subval == 7)
        {
          if (randint (100) < 40)
            {
              t->p1 = -1;
              t->flags |= 0x40000000UL;
              t->cost = 0;
            }
          else
            {
              t->p1 = 1;
            }
        }
      else if (t->subval == 8)
        {
          do
            {
              t->p1 += randint (4);
            }
          while (randint (100) <= special);
          t->cost *= t->p1;
        }
      else if (t->subval == 22)
        {
          do
            {
              t->todam++;
              t->cost = (int)((float)t->cost * 1.4f);
            }
          while (randint (100) <= special);
          if (randint (100) < 40)
            {
              t->todam = -t->todam;
              t->flags |= 0x40000000UL;
              t->cost = 0;
            }
        }
      else if (t->subval == 23)
        {
          do
            {
              t->tohit++;
              t->cost *= 2;
            }
          while (randint (100) <= special);
          if (randint (100) < 40)
            {
              t->tohit = -t->tohit;
              t->flags |= 0x40000000UL;
              t->cost = 0;
            }
        }
      else if (t->subval == 24)
        {
          do
            {
              t->toac++;
              t->cost = (int)((float)t->cost * 1.5f);
            }
          while (randint (120) <= special);
          if (randint (100) < 40)
            {
              /* Exact moria.obj 0964c quirk: negates tohit instead of toac */
              t->tohit = -t->tohit;
              t->flags |= 0x40000000UL;
              t->cost = 0;
            }
        }
      break;

    case 40: /* Amulets (exact moria.obj proc_08847) */
      if (t->subval >= 1 && t->subval <= 6)
        {
          if (randint (100) < 40)
            {
              do
                {
                  t->p1--;
                }
              while (randint (100) <= special);
              t->flags |= 0x40000000UL;
              t->cost = 0;
            }
          else
            {
              do
                {
                  t->p1++;
                  t->cost *= 2;
                }
              while (randint (100) <= special);
            }
        }
      else if (t->subval == 7)
        {
          do
            {
              t->p1 += randint (3);
            }
          while (randint (100) <= special);
          t->cost *= t->p1;
        }
      break;

    case 65: /* Wands (exact moria.obj 096f0..098be 22-case charge table) */
      switch (t->subval)
        {
        case 1:
        case 9:
        case 14:
        case 16:
        case 22:
          t->p1 = randint (10) + 5;
          break;
        case 2:
        case 4:
        case 6:
        case 13:
          t->p1 = randint (8) + 5;
          break;
        case 3:
        case 17:
          t->p1 = randint (5) + 5;
          break;
        case 5:
          t->p1 = randint (4) + 2;
          break;
        case 7:
        case 8:
          t->p1 = randint (20) + 10;
          break;
        case 10:
          t->p1 = randint (12) + 5;
          break;
        case 11:
          t->p1 = randint (10) + 10;
          break;
        case 12:
          t->p1 = randint (4) + 3;
          break;
        case 15:
          t->p1 = randint (5) + 2;
          break;
        case 18:
          t->p1 = randint (5) + 3;
          break;
        case 19:
        case 20:
        case 21:
          t->p1 = randint (8) + 3;
          break;
        default:
          t->p1 = randint (10) + 5;
          break;
        }
      break;

    case 55: /* Staffs (exact moria.obj 098c1..09acc 25-case charge table) */
      switch (t->subval)
        {
        case 1:
        case 4:
        case 8:
          t->p1 = randint (20) + 10;
          break;
        case 2:
          t->p1 = randint (8) + 5;
          break;
        case 3:
        case 13:
        case 14:
        case 15:
        case 18:
        case 19:
          t->p1 = randint (5) + 5;
          break;
        case 5:
          t->p1 = randint (15) + 5;
          break;
        case 6:
          t->p1 = randint (4) + 4;
          break;
        case 7:
          t->p1 = randint (5) + 2;
          break;
        case 9:
          t->p1 = randint (3) + 2;
          break;
        case 10:
          t->p1 = randint (12) + 10;
          break;
        case 11:
          t->p1 = randint (5);
          break;
        case 12:
        case 16:
        case 21:
          t->p1 = randint (10) + 10;
          break;
        case 17:
        case 20:
        case 22:
        case 23:
          t->p1 = randint (3) + 3;
          break;
        case 24:
          t->p1 = randint (3);
          break;
        case 25:
          t->p1 = randint (10) + 5;
          break;
        default:
          t->p1 = randint (5) + 5;
          break;
        }
      break;

    case 2: /* Chests (exact moria.obj 09b28..09d10) */
      tmp = randint (t->level > 0 ? t->level : 1) + 4;
      if (tmp == 1)
        {
          append_ego (t, "^ (Empty)");
        }
      else if (tmp == 2)
        {
          t->p1 |= 1;
          append_ego (t, "^ (Locked)");
        }
      else if (tmp <= 4)
        {
          t->p1 |= 17;
          append_ego (t, "^ (Poison Needle)");
        }
      else if (tmp <= 6)
        {
          t->p1 |= 33;
          append_ego (t, "^ (Poison Needle)");
        }
      else if (tmp <= 9)
        {
          t->p1 |= 65;
          append_ego (t, "^ (Gas Trap)");
        }
      else if (tmp <= 11)
        {
          t->p1 |= 129;
          append_ego (t, "^ (Explosion Device)");
        }
      else if (tmp <= 14)
        {
          t->p1 |= 257;
          append_ego (t, "^ (Summoning Runes)");
        }
      else if (tmp <= 17)
        {
          t->p1 |= 113;
          append_ego (t, "^ (Multiple Traps)");
        }
      else
        {
          t->p1 |= 385;
          append_ego (t, "^ (Multiple Traps)");
        }
      break;

    case 10:
    case 11:
    case 12: /* Pebbles, Bolts, Arrows (exact moria.obj 09d13..09ffb) */
      if (randint (100) < chance)
        {
          do
            {
              if (randint (100) < 60)
                {
                  t->tohit++;
                  t->cost = (int)((float)t->cost * 1.5f);
                }
              else
                {
                  t->todam++;
                  t->cost = (int)((float)t->cost * 1.8f);
                }
            }
          while (randint (100) <= special);
          if (randint (240) < special && (t->tval == 11 || t->tval == 12))
            {
              tmp = randint (10);
              if (tmp <= 3)
                {
                  append_ego (t, " of Slaying");
                  t->tohit += randint (5);
                  t->todam += randint (5);
                  t->cost = (t->tohit * 10 + t->cost + t->todam * 10 + 100) * 5;
                }
              else if (tmp <= 5)
                {
                  t->flags |= 0x00040000UL;
                  t->tohit += 2;
                  t->todam += 4;
                  append_ego (t, " of Fire");
                  t->cost = (t->cost + 100) * 10;
                }
              else if (tmp <= 7)
                {
                  t->flags |= 0x00008000UL;
                  t->tohit += randint (5);
                  t->todam += randint (5);
                  append_ego (t, " of Slay Evil");
                  t->cost *= 12;
                }
              else if (tmp <= 9)
                {
                  t->flags |= 0x01004000UL;
                  t->tohit += randint (5);
                  t->todam += randint (5);
                  append_ego (t, " of Slay Monster");
                  t->cost *= 18;
                }
              else
                {
                  t->flags |= 0x00002000UL;
                  t->tohit += 10;
                  t->todam += 10;
                  append_ego (t, " of Dragon Slaying");
                  t->cost = (t->cost + 100) * 25;
                }
            }
        }
      else if (randint (120) < chance)
        {
          do
            {
              t->tohit -= randint (2);
              t->todam -= randint (2);
            }
          while (randint (100) <= special);
          t->flags |= 0x40000000UL;
          t->cost = 0;
        }
      t->number = randint (6) + randint (6) + randint (6);
      t->cost *= t->number;
      {
        static int cur_subval = 0;
        cur_subval++;
        if (cur_subval >= 0x7ffff000)
          cur_subval = 1;
        t->subval = 512 + cur_subval;
      }
      break;

    default:
      break;
    }
}
