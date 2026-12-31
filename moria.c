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

boolean
test_hit (int bth, int level, int pth, int ac)
{
  /* Exact moria.obj proc_1c9f5: cancels rest/search, then randint(bth +
   * level*3 + pth*3) > ac */
  int i;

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

  i = bth + level * 3 + pth * 3;
  if (i < 1)
    {
      i = 1;
    }
  if (randint (i) > ac)
    {
      return TRUE;
    }
  if (randint (10) == 1)
    {
      return TRUE;
    }
  return FALSE;
}

int
critical_blow (int weight, int plus, int dam)
{
  /* Exact moria.obj proc_0d6ad */
  if (randint (1000) <= plus + 2 * weight + py.misc.lev)
    {
      int roll = weight + randint (80);
      if (roll < 40)
        {
          msg_print ("It was a good hit! (x2 damage)");
          return dam * 2 + 5;
        }
      else if (roll < 70)
        {
          msg_print ("It was an excellent hit! (x3 damage)");
          return dam * 3 + 10;
        }
      else if (roll < 90)
        {
          msg_print ("It was a superb hit! (x4 damage)");
          return dam * 4 + 15;
        }
      else
        {
          msg_print ("It was a *GREAT* hit! (x5 damage)");
          return dam * 5 + 20;
        }
    }
  return dam;
}

int
tot_dam (const treasure_type *item, int tdam, const creature_type *monster)
{
  /* Exact moria.obj proc_2030e: applies to tval in {10,11,12,20,21,22,23},
   * independent stacking multipliers (*2 for FT/FB, *3 for SU/SE/SM/SD) */
  if (item != NULL && monster != NULL
      && ((item->tval >= 10 && item->tval <= 12)
          || (item->tval >= 20 && item->tval <= 23)))
    {
      if ((item->flags & 0x00040000UL) != 0UL
          && (monster->cdefense & 0x00040000UL) != 0UL)
        {
          tdam *= 2; /* (FT) Flame Tongue */
        }
      if ((item->flags & 0x00020000UL) != 0UL
          && (monster->cdefense & 0x00020000UL) != 0UL)
        {
          tdam *= 2; /* (FB) Frost Brand */
        }
      if ((item->flags & 0x00010000UL) != 0UL
          && (monster->cdefense & 0x00010000UL) != 0UL)
        {
          tdam *= 3; /* (SU) Slay Undead */
        }
      if ((item->flags & 0x00008000UL) != 0UL
          && (monster->cdefense & 0x00008000UL) != 0UL)
        {
          tdam *= 3; /* (SE) Slay Evil */
        }
      if ((item->flags & 0x00004000UL) != 0UL
          && (monster->cdefense & 0x00004000UL) != 0UL)
        {
          tdam *= 3; /* (SM) Slay Monster */
        }
      if ((item->flags & 0x00002000UL) != 0UL
          && (monster->cdefense & 0x00002000UL) != 0UL)
        {
          tdam *= 3; /* (SD) Slay Dragon */
        }
    }
  return tdam;
}

void
py_attack (int y, int x)
{
  /* Exact moria.obj proc_203de */
  int monptr, blows, dam, bth, wtohit;
  monster_type *m;
  creature_type *c;
  treasure_type *wpn;
  vtype mname, msg;

  monptr = cave[y][x].cptr;
  if (monptr < 1 || monptr > MAX_MALLOC)
    {
      return;
    }
  m = &m_list[monptr];
  c = &c_list[m->mptr];
  wpn = &inventory[EQUIP_WIELD];

  if (py.flags.afraid > 0)
    {
      msg_print ("You are afraid!");
      return;
    }

  m->csleep = 0;
  if (py.flags.blind > 0
      || ((c->cmove & 0x00010000UL) != 0UL && !py.flags.see_inv))
    {
      strcpy (mname, "it");
    }
  else
    {
      find_monster_name (m->mptr, mname, FALSE);
    }

  if (wpn->tval > 0)
    {
      blows = attack_blows (wpn->weight, &wtohit);
    }
  else
    {
      blows = 2;
      wtohit = -2;
    }
  bth = py.misc.bth;

  do
    {
      if (test_hit (bth, py.misc.lev, py.misc.ptohit + wtohit, c->ac))
        {
          sprintf (msg, "You hit %s.", mname);
          msg_print (msg);
          if (wpn->tval > 0)
            {
              dam = damroll (wpn->damage);
              dam = tot_dam (wpn, dam, c);
              dam = critical_blow (wpn->weight, py.misc.ptohit + wtohit, dam);
            }
          else
            {
              dam = damroll (bare_hands);
              dam = critical_blow (1, 0, dam);
            }
          dam += py.misc.ptodam;
          if (dam < 0)
            {
              dam = 0;
            }
          if (wpn->tval == 11 || wpn->tval == 12)
            {
              if (wpn->tohit > -10)
                {
                  wpn->tohit--;
                }
              if (wpn->todam > -10)
                {
                  wpn->todam--;
                }
              calc_bonuses ();
            }
          if (py.flags.confuse_monster)
            {
              py.flags.confuse_monster = FALSE;
              m->confused = TRUE;
              msg_print ("Your hands stop glowing.");
            }
          m->hp = (worlint)(m->hp - dam);
          if (m->hp <= 0)
            {
              int m_idx = m->mptr;
              int exp_gain;
              sprintf (msg, "You have slain %s.", mname);
              msg_print (msg);
              monster_death (m->fy, m->fx, c->cmove);
              exp_gain = (int)((((double)c->level
                                 / (double)(py.misc.lev > 0 ? py.misc.lev : 1))
                                * (double)c->mexp)
                               + 0.5);
              py.misc.exp += exp_gain;
              delete_monster (monptr);
              lite_spot (y, x);
              gain_level ();
              (void)m_idx;
              return;
            }
        }
      else
        {
          sprintf (msg, "You miss %s.", mname);
          msg_print (msg);
        }
      blows--;
    }
  while (blows >= 1);
}

void
hit_trap (int *y, int *x)
{
  /* Exact moria.obj proc_1dc9c (all 14 trap types) */
  int t = cave[*y][*x].tptr;
  int dam, ac, i;

  if (t < 1 || t > MAX_TALLOC)
    {
      return;
    }
  change_trap (*y, *x);
  dam = damroll (t_list[t].damage);
  if (dam < 1)
    {
      dam = 1;
    }
  ac = py.misc.pac + py.misc.ptoac;

  switch (t_list[t].subval)
    {
    case 1: /* Open pit */
      msg_print ("You fell into a pit!");
      if (py.flags.ffall)
        {
          msg_print ("You gently float down.");
        }
      else
        {
          take_hit (dam, "an open pit.");
        }
      break;
    case 2: /* Arrow trap */
      if (test_hit (125, 0, 0, ac))
        {
          take_hit (dam, "an arrow trap.");
          msg_print ("An arrow hits you.");
        }
      else
        {
          msg_print ("An arrow barely misses you.");
        }
      break;
    case 3: /* Covered pit */
      msg_print ("You fell into a covered pit.");
      if (py.flags.ffall)
        {
          msg_print ("You gently float down.");
        }
      else
        {
          take_hit (dam, "a covered pit.");
        }
      pusht (t);
      cave[*y][*x].tptr = 0;
      place_trap (*y, *x, 2, 1);
      break;
    case 4: /* Trap door */
      msg_print ("You fell through a trap door!");
      dun_level++;
      moria_flag = TRUE;
      if (py.flags.ffall)
        {
          msg_print ("You gently float down.");
        }
      else
        {
          take_hit (dam, "a trap door.");
        }
      break;
    case 5: /* Sleeping gas */
      if (py.flags.paralysis != 0)
        {
          break;
        }
      msg_print ("A strange white mist surrounds you!");
      if (py.flags.free_act)
        {
          msg_print ("You are unaffected.");
        }
      else
        {
          msg_print ("You fall asleep.");
          py.flags.paralysis += randint (10) + 4;
        }
      break;
    case 6: /* Loose rock */
      msg_print ("Hmmm, there was something under this rock.");
      pusht (t);
      cave[*y][*x].tptr = 0;
      place_object (*y, *x);
      break;
    case 7: /* Poison dart */
      if (test_hit (125, 0, 0, ac))
        {
          if (!py.flags.sustain_str)
            {
              take_hit (dam, "a dart trap.");
              msg_print ("A small dart weakens you!");
              lose_str ();
            }
          else
            {
              msg_print ("A small dart hits you.");
            }
        }
      else
        {
          msg_print ("A small dart barely misses you.");
        }
      break;
    case 8: /* Teleport trap */
      msg_print ("You hit a teleport trap!");
      teleport (100);
      break;
    case 9: /* Falling rock */
      msg_print ("You are hit by falling rock");
      take_hit (dam, "falling rock.");
      pusht (t);
      cave[*y][*x].tptr = 0;
      {
        int rp;
        popt (&rp);
        cave[*y][*x].tptr = (worlint)rp;
        t_list[rp] = rubble;
        cave[*y][*x].fopen = FALSE;
        lite_spot (*y, *x);
      }
      break;
    case 10: /* Corrosive gas */
      msg_print ("A strange red gas surrounds you.");
      corrode_gas ("corrosion gas.");
      break;
    case 11: /* Summoning rune */
      {
        int n = randint (4);
        for (i = 0; i < n; i++)
          {
            summon_monster (*y, *x, FALSE);
          }
      }
      break;
    case 12: /* Fire trap */
      msg_print ("You are enveloped in flames!");
      fire_dam (dam, "fire.");
      break;
    case 13: /* Acid trap */
      msg_print ("You are splashed with acid!");
      acid_dam (dam, "acid.");
      break;
    case 14: /* Poison gas */
      msg_print ("A pungent green gas surrounds you!");
      poison_gas (dam, "poison gas.");
      break;
    default:
      msg_print ("Unknown trap value");
      break;
    }
}

void
search (int y, int x, int chance)
{
  /* Exact moria.obj proc_1cbfc */
  int i, j, t;

  if (py.flags.confused + py.flags.blind > 0)
    {
      chance = chance / 10;
    }
  for (i = y - 1; i <= y + 1; i++)
    {
      for (j = x - 1; j <= x + 1; j++)
        {
          if (!in_bounds (i, j) || (i == y && j == x))
            {
              continue;
            }
          if (randint (100) < chance)
            {
              t = cave[i][j].tptr;
              if (t < 1 || t > MAX_TALLOC)
                {
                  continue;
                }
              if (t_list[t].tval == 101)
                {
                  vtype smsg;
                  change_trap (i, j);
                  sprintf (smsg, "You have found %s.", t_list[t].name);
                  msg_print (smsg);
                  find_flag = FALSE;
                }
              else if (t_list[t].tval == 109)
                {
                  t_list[t] = door_list[2];
                  cave[i][j].fm = TRUE;
                  lite_spot (i, j);
                  msg_print ("You have found something!");
                  find_flag = FALSE;
                }
            }
        }
    }
}

void
look (void)
{
  /* Exact moria.obj proc_21caa: blind check, secret door hides as granite,
   * full LOS scan */
  int dir, y, x, steps;
  vtype msg, desc;
  boolean found;

  if (!get_dir ("Look which direction?", &dir, NULL, NULL, NULL))
    {
      return;
    }
  if (py.flags.blind > 0)
    {
      msg_print ("You can't see a damn thing!");
      return;
    }
  y = char_row;
  x = char_col;
  found = FALSE;
  for (steps = 0; steps <= MAX_SIGHT; steps++)
    {
      if (!move_dir (dir, &y, &x))
        {
          break;
        }
      if (cave[y][x].pl || cave[y][x].tl || cave[y][x].fm)
        {
          if (cave[y][x].cptr > 0)
            {
              int mid = m_list[cave[y][x].cptr].mptr;
              if ((c_list[mid].cmove & 0x00010000UL) == 0UL
                  || py.flags.see_inv)
                {
                  sprintf (msg, "You see a %s.", c_list[mid].name);
                  msg_print (msg);
                  found = TRUE;
                }
            }
          if (cave[y][x].tptr > 0)
            {
              int tv = t_list[cave[y][x].tptr].tval;
              if (tv == 109)
                {
                  msg_print ("You see a granite wall.");
                  found = TRUE;
                }
              else if (tv != 101)
                {
                  objdes (desc, cave[y][x].tptr, TRUE);
                  sprintf (msg, "You see %s", desc);
                  msg_print (msg);
                  found = TRUE;
                }
            }
          if (!cave[y][x].fopen)
            {
              if (cave[y][x].fval == rock_wall2.ftval)
                {
                  msg_print ("You see some dark rock.");
                  found = TRUE;
                }
              else if (cave[y][x].fval == rock_wall3.ftval)
                {
                  msg_print ("You see a quartz vein.");
                  found = TRUE;
                }
              else if (cave[y][x].fval == rock_wall1.ftval
                       || cave[y][x].fval == boundry_wall.ftval)
                {
                  msg_print ("You see a granite wall.");
                  found = TRUE;
                }
              break;
            }
        }
      else if (!cave[y][x].fopen)
        {
          break;
        }
    }
  if (!found)
    {
      msg_print ("You see nothing of interest in that direction.");
    }
}

static void
chest_trap (int y, int x)
{
  /* Exact moria.obj proc_20ab1: chest trap bits live in t_list[t].p1 */
  int t = cave[y][x].tptr;
  int p, i;

  if (t < 1 || t > MAX_TALLOC)
    {
      return;
    }
  p = t_list[t].p1;
  if ((p & 16) != 0)
    {
      msg_print ("A small needle has pricked you!");
      if (!py.flags.sustain_str)
        {
          py.stat.cstr = de_statp (py.stat.cstr);
          take_hit (damroll ("1d4"), "a poison needle.");
          prt_stat ("STR : ", py.stat.cstr, 7);
          calc_bonuses ();
          msg_print ("You feel weakened!");
        }
      else
        {
          msg_print ("You are unaffected.");
        }
    }
  if ((p & 32) != 0)
    {
      msg_print ("A small needle has pricked you!");
      take_hit (damroll ("1d6"), "a poison needle.");
      py.flags.poisoned += randint (20) + 10;
      prt_poisoned ();
    }
  if ((p & 64) != 0)
    {
      msg_print ("A puff of yellow gas surrounds you!");
      if (py.flags.free_act)
        {
          msg_print ("You are unaffected.");
        }
      else
        {
          msg_print ("You choke and pass out.");
          py.flags.paralysis = randint (20) + 10;
        }
    }
  if ((p & 128) != 0)
    {
      msg_print ("There is a sudden explosion!");
      pusht (t);
      cave[y][x].tptr = 0;
      lite_spot (y, x);
      take_hit (damroll ("5d8"), "an exploding chest.");
    }
  if ((p & 256) != 0)
    {
      for (i = 0; i < 3; i++)
        {
          summon_monster (y, x, FALSE);
        }
    }
  if (cave[y][x].tptr == t)
    {
      t_list[t].p1 &= 1;
    }
}

void
openobject (void)
{
  int dir, y, x, t;

  y = char_row;
  x = char_col;
  if (!get_dir ("Which direction?", &dir, NULL, &y, &x))
    {
      free_turn_flag = TRUE;
      return;
    }
  t = cave[y][x].tptr;
  if (t > 0 && t_list[t].tval == 105)
    {
      t_list[t] = door_list[1];
      cave[y][x].fopen = TRUE;
      lite_spot (y, x);
    }
  else if (t > 0 && t_list[t].tval == 2)
    {
      if (py.flags.confused > 0)
        {
          msg_print ("You are too confused to pick the lock.");
          return;
        }
      if ((t_list[t].p1 & 1) != 0)
        {
          if (randint (100)
              < py.misc.disarm + py.misc.lev - t_list[t].level * 2)
            {
              msg_print ("You have picked the lock.");
              t_list[t].p1 &= ~1;
              if (t_list[t].level > 0)
                {
                  py.misc.exp += t_list[t].level;
                  gain_level ();
                }
            }
          else
            {
              msg_print ("You failed to pick the lock.");
              return;
            }
        }
      if ((t_list[t].p1 & ~1) != 0)
        {
          chest_trap (y, x);
        }
      if (!death && cave[y][x].tptr > 0)
        {
          /* Exact moria.obj proc_20de8: mark chest " (Empty)", leave on floor,
           * spawn chest tier loot via monster_death(y, x, flags), zero flags */
          char *pos = strchr (t_list[t].name, '(');
          if (pos != NULL)
            {
              if (pos > t_list[t].name && *(pos - 1) == ' ')
                pos--;
              *pos = '\0';
            }
          if (strlen (t_list[t].name) + 8 < sizeof (t_list[t].name))
            {
              strcat (t_list[t].name, " (Empty)");
            }
          known2 (t_list[t].name);
          t_list[t].p1 = 0;
          monster_death (y, x, t_list[t].flags);
          t_list[t].flags = 0UL;
        }
    }
  else
    {
      msg_print ("I do not see anything you can open there.");
      free_turn_flag = TRUE;
    }
}

void
closeobject (void)
{
  int dir, y, x, t;

  y = char_row;
  x = char_col;
  if (!get_dir ("Which direction?", &dir, NULL, &y, &x))
    {
      free_turn_flag = TRUE;
      return;
    }
  t = cave[y][x].tptr;
  if (t > 0 && t_list[t].tval == 104)
    {
      if (cave[y][x].cptr == 0)
        {
          t_list[t] = door_list[2];
          cave[y][x].fopen = FALSE;
          lite_spot (y, x);
        }
      else
        {
          vtype cmsg;
          sprintf (cmsg, "The %s is in your way!",
                   c_list[m_list[cave[y][x].cptr].mptr].name);
          msg_print (cmsg);
        }
    }
  else
    {
      msg_print ("I do not see anything you can close there.");
      free_turn_flag = TRUE;
    }
}

void
disarm_trap (void)
{
  /* Exact moria.obj proc_21861 */
  int dir, y, x, t, tot;

  y = char_row;
  x = char_col;
  if (!get_dir ("Which direction?", &dir, NULL, &y, &x))
    {
      free_turn_flag = TRUE;
      return;
    }
  t = cave[y][x].tptr;
  if (t <= 0)
    {
      msg_print ("I do not see anything to disarm there.");
      free_turn_flag = TRUE;
      return;
    }
  tot = py.misc.disarm + py.misc.lev * 2;
  if (t_list[t].tval == 102)
    {
      if (py.flags.confused > 0)
        {
          msg_print ("You blunder into the trap!");
          hit_trap (&y, &x);
        }
      else if (randint (100) < tot - t_list[t].level)
        {
          int exp_add = t_list[t].p1;
          pusht (t);
          cave[y][x].tptr = 0;
          lite_spot (y, x);
          if (exp_add > 0)
            {
              py.misc.exp += exp_add;
              gain_level ();
            }
          msg_print ("You have disarmed the trap.");
        }
      else
        {
          msg_print ("You failed to disarm the trap.");
          if (randint (100) <= 5)
            {
              hit_trap (&y, &x);
            }
        }
    }
  else if (t_list[t].tval == 2)
    {
      if ((t_list[t].p1 & ~1) == 0)
        {
          msg_print ("The chest was not trapped.");
        }
      else if (py.flags.confused + py.flags.blind == 0
               && randint (100) < tot - t_list[t].level)
        {
          char *pos;
          t_list[t].p1 &= 1;
          pos = strstr (t_list[t].name, " (");
          if (pos != NULL)
            {
              *pos = '\0';
            }
          if (strlen (t_list[t].name) + 11 < sizeof (t_list[t].name))
            {
              strcat (t_list[t].name, " (Disarmed)");
            }
          known2 (t_list[t].name);
          if (t_list[t].level > 0)
            {
              py.misc.exp += t_list[t].level;
              gain_level ();
            }
          msg_print ("You have disarmed the chest.");
        }
      else if (py.flags.confused + py.flags.blind == 0 && randint (100) < 75)
        {
          msg_print ("You failed to disarm the chest.");
        }
      else
        {
          msg_print ("You set a trap off!");
          chest_trap (y, x);
        }
    }
  else
    {
      msg_print ("I do not see anything to disarm there.");
      free_turn_flag = TRUE;
    }
}

void
tunnel (void)
{
  /* Exact moria.obj proc_213c2 */
  int dir, y, x, t, power, fval;

  y = char_row;
  x = char_col;
  if (!get_dir ("Which direction?", &dir, NULL, &y, &x))
    {
      free_turn_flag = TRUE;
      return;
    }
  power = py.stat.cstr;
  if (inventory[EQUIP_WIELD].tval > 0
      && (inventory[EQUIP_WIELD].flags & 0x20000000UL) != 0UL)
    {
      power += inventory[EQUIP_WIELD].p1 * 50 + 25;
    }

  fval = cave[y][x].fval;
  if (fval == boundry_wall.ftval)
    {
      msg_print ("This seems to be permanent rock.");
      return;
    }
  if (fval == rock_wall2.ftval)
    {
      if (power > randint (700) + 10)
        {
          cave[y][x].fval = (worlint)corr_floor1.ftval;
          cave[y][x].fchar = corr_floor1.ftchar;
          cave[y][x].fopen = TRUE;
          lite_spot (y, x);
          msg_print ("You have finsihed the tunnel.");
        }
      else
        {
          msg_print ("You tunnel into the magma intrusion.");
        }
      return;
    }
  if (fval == rock_wall3.ftval)
    {
      if (power > randint (450) + 10)
        {
          cave[y][x].fval = (worlint)corr_floor1.ftval;
          cave[y][x].fchar = corr_floor1.ftchar;
          cave[y][x].fopen = TRUE;
          lite_spot (y, x);
          msg_print ("You have finsihed the tunnel.");
        }
      else
        {
          msg_print ("You tunnel into the quartz vein.");
        }
      return;
    }
  if (fval == rock_wall1.ftval)
    {
      if (power > randint (1500) + 100)
        {
          cave[y][x].fval = (worlint)corr_floor1.ftval;
          cave[y][x].fchar = corr_floor1.ftchar;
          cave[y][x].fopen = TRUE;
          lite_spot (y, x);
          msg_print ("You have finsihed the tunnel.");
        }
      else
        {
          msg_print ("You tunnel into the granite wall.");
        }
      return;
    }
  t = cave[y][x].tptr;
  if (t > 0)
    {
      if (t_list[t].tval == 103)
        {
          if (power > randint (200))
            {
              pusht (t);
              cave[y][x].tptr = 0;
              cave[y][x].fm = FALSE;
              cave[y][x].fopen = TRUE;
              msg_print ("You have removed the rubble.");
              if (randint (10) == 1)
                {
                  place_object (y, x);
                  if (cave[y][x].pl || cave[y][x].tl)
                    {
                      msg_print ("You have found something!");
                    }
                }
              lite_spot (y, x);
            }
          else
            {
              msg_print ("You dig in the rubble...");
            }
        }
      else if (t_list[t].tval == 109)
        {
          msg_print ("You tunnel into the granite wall.");
          search (char_row, char_col, py.misc.srh);
        }
      else
        {
          msg_print ("You can't tunnel through that.");
        }
      return;
    }
  msg_print ("Tunnel through what?  Empty air???");
  free_turn_flag = TRUE;
}

static int
equip_slot_for (int tval)
{
  switch (tval)
    {
    case 20:
    case 21:
    case 22:
    case 23:
    case 25:
      return EQUIP_WIELD;
    case 33:
      return EQUIP_HEAD;
    case 40:
      return EQUIP_NECK;
    case 35:
    case 36:
      return EQUIP_BODY;
    case 34:
      return EQUIP_ARM;
    case 31:
      return EQUIP_HANDS;
    case 45:
      return (inventory[EQUIP_RIGHT].tval == 0) ? EQUIP_RIGHT : EQUIP_LEFT;
    case 30:
      return EQUIP_FEET;
    case 32:
      return EQUIP_OUTER;
    case 15:
      return EQUIP_LIGHT;
    default:
      return 0;
    }
}

void
wear (void)
{
  int item_val, slot, i, eq_idx;
  boolean redr = FALSE;
  treasure_type old_item, new_item;
  vtype desc, msg;

  if (inven_ctr == 0)
    {
      msg_print ("You are not carrying anything.");
      free_turn_flag = TRUE;
      return;
    }
  if (!get_item (&item_val, "Which one? ", &redr, 1, inven_ctr))
    {
      if (redr)
        {
          draw_cave ();
        }
      free_turn_flag = TRUE;
      return;
    }
  if (redr)
    {
      draw_cave ();
    }

  slot = equip_slot_for (inventory[item_val].tval);
  if (slot == 0)
    {
      msg_print ("I don't see how you are going to use that.");
      free_turn_flag = TRUE;
      return;
    }
  new_item = inventory[item_val];
  new_item.number = 1;
  inven_destroy (item_val);

  if (inventory[slot].tval > 0)
    {
      if ((inventory[slot].flags & 0x40000000UL) != 0UL)
        {
          objdes_item (desc, &inventory[slot], FALSE);
          sprintf (msg, "The %s you are %s appears to be cursed.", desc,
                   (slot == EQUIP_WIELD) ? "wielding" : "wearing");
          msg_print (msg);
          inven_carry (&new_item);
          return;
        }
      old_item = inventory[slot];
      py_bonuses (&old_item, -1);
      inven_carry (&old_item);
      equip_ctr--;
    }

  inventory[slot] = new_item;
  equip_ctr++;
  py_bonuses (&inventory[slot], 1);
  prt_ac ();
  eq_idx = 0;
  for (i = EQUIP_WIELD; i < slot; i++)
    {
      if (inventory[i].tval > 0)
        {
          eq_idx++;
        }
    }
  objdes_item (desc, &inventory[slot], TRUE);
  if (slot == EQUIP_WIELD)
    {
      sprintf (msg, "You are wielding %s (%c)", desc, (char)('a' + eq_idx));
    }
  else
    {
      sprintf (msg, "You are wearing %s (%c)", desc, (char)('a' + eq_idx));
    }
  msg_print (msg);
}

void
takeoff (void)
{
  char ch;
  int i, count, slot, pos, slots[10];
  treasure_type old_item;
  vtype desc, msg;

  if (inven_ctr >= INVEN_MAX)
    {
      msg_print ("You will have to drop something first.");
      free_turn_flag = TRUE;
      return;
    }
  count = 0;
  for (i = 0; i < 10; i++)
    {
      if (inventory[EQUIP_WIELD + i].tval > 0)
        {
          slots[count++] = EQUIP_WIELD + i;
        }
    }
  if (count == 0)
    {
      msg_print ("You are not currently equipped.");
      free_turn_flag = TRUE;
      return;
    }
  clear_screen (1, 1);
  show_equip (2);
  sprintf (msg, "(a-%c, * for equipment list, <ESCAPE> to exit) Take off what ?",
           (char)('a' + count - 1));
  if (!get_com (msg, &ch))
    {
      draw_cave ();
      free_turn_flag = TRUE;
      return;
    }
  draw_cave ();
  if (ch < 'a' || ch >= (char)('a' + count))
    {
      free_turn_flag = TRUE;
      return;
    }
  slot = slots[ch - 'a'];
  if ((inventory[slot].flags & 0x40000000UL) != 0UL)
    {
      msg_print ("Hmmm, it seems to be cursed...");
      return;
    }
  old_item = inventory[slot];
  py_bonuses (&old_item, -1);
  inventory[slot] = blank_treasure;
  equip_ctr--;
  pos = inven_carry (&old_item);
  prt_ac ();
  objdes_item (desc, &old_item, TRUE);
  if (slot == EQUIP_WIELD)
    {
      sprintf (msg, "Was wielding %s (%c)", desc,
               (char)('a' + (pos > 0 ? pos - 1 : 0)));
    }
  else
    {
      sprintf (msg, "Was wearing %s (%c)", desc,
               (char)('a' + (pos > 0 ? pos - 1 : 0)));
    }
  msg_print (msg);
}

void
drop (void)
{
  int item_val;
  boolean redr = FALSE;
  vtype desc, msg;

  if (cave[char_row][char_col].tptr != 0)
    {
      msg_print ("There is something there already.");
      free_turn_flag = TRUE;
      return;
    }
  if (!get_item (&item_val, "Which one? ", &redr, 1, inven_ctr))
    {
      if (redr)
        {
          draw_cave ();
        }
      free_turn_flag = TRUE;
      return;
    }
  if (redr)
    {
      draw_cave ();
    }
  objdes_item (desc, &inventory[item_val], TRUE);
  inven_drop (item_val, char_row, char_col);
  sprintf (msg, "Dropped %s.", desc);
  msg_print (msg);
}

static void
drop_throw (int y, int x, const treasure_type *item)
{
  /* Exact moria.obj proc_22696: 10% vanish, up to 10 random adjacent tile
   * probes */
  int ny = y, nx = x, tries = 0;
  boolean placed = FALSE;

  if (randint (10) > 1)
    {
      do
        {
          if (in_bounds (ny, nx) && cave[ny][nx].fopen
              && cave[ny][nx].tptr == 0)
            {
              placed = TRUE;
            }
          else
            {
              ny = y + randint (3) - 2;
              nx = x + randint (3) - 2;
              tries++;
            }
        }
      while (!placed && tries <= 9);
    }
  if (placed)
    {
      int cur_pos;
      popt (&cur_pos);
      cave[ny][nx].tptr = (worlint)cur_pos;
      t_list[cur_pos] = *item;
      lite_spot (ny, nx);
    }
  else
    {
      vtype idesc, msg;
      objdes_item (idesc, item, FALSE);
      sprintf (msg, "The %s dissapears.", idesc);
      msg_print (msg);
    }
}

void
throw_object (void)
{
  /* Exact moria.obj proc_2206a + facts (0x22505) + drop_throw (0x22696) */
  int item_val, dir, y, x, oy, ox, dist, w, tbth, tpth, tdam, tdis;
  boolean redr = FALSE, done = FALSE;
  treasure_type item;
  treasure_type *wpn = &inventory[EQUIP_WIELD];

  if (inven_ctr <= 0)
    {
      msg_print ("But you are not carrying anything.");
      free_turn_flag = TRUE;
      return;
    }
  if (!get_item (&item_val, "Fire/Throw which one?", &redr, 1, inven_ctr))
    {
      if (redr)
        {
          draw_cave ();
        }
      free_turn_flag = TRUE;
      return;
    }
  if (redr)
    {
      draw_cave ();
    }
  if (!get_dir ("Which direction?", &dir, NULL, NULL, NULL))
    {
      free_turn_flag = TRUE;
      return;
    }
  if (py.flags.confused > 0)
    {
      msg_print ("You are confused...");
      do
        {
          dir = randint (9);
        }
      while (dir == 5);
    }
  item = inventory[item_val];
  item.number = 1;
  inven_destroy (item_val);

  /* Exact moria.obj facts() (0x22505) */
  w = (item.weight < 1 || item.subval > 511) ? 1 : item.weight;
  tdam = damroll (item.damage) + item.todam;
  tbth = (int)((double)py.misc.bthb * 0.75);
  tpth = py.misc.ptohit + item.tohit;
  tdis = (py.stat.cstr + 20) / w;
  if (tdis > 10)
    {
      tdis = 10;
    }
  if (wpn->tval == 20)
    {
      switch (wpn->p1)
        {
        case 1:
          if (item.tval == 10)
            {
              tbth = py.misc.bthb;
              tpth += wpn->tohit;
              tdam += 1;
              tdis = 20;
            }
          break;
        case 2:
          if (item.tval == 12)
            {
              tbth = py.misc.bthb;
              tpth += wpn->tohit;
              tdam += 1;
              tdis = 25;
            }
          break;
        case 3:
          if (item.tval == 12)
            {
              tbth = py.misc.bthb;
              tpth += wpn->tohit;
              tdam += 2;
              tdis = 30;
            }
          break;
        case 4:
          if (item.tval == 12)
            {
              tbth = py.misc.bthb;
              tpth += wpn->tohit;
              tdam += 2;
              tdis = 35;
            }
          break;
        case 5:
          if (item.tval == 11)
            {
              tbth = py.misc.bthb;
              tpth += wpn->tohit;
              tdam += 1;
              tdis = 25;
            }
          break;
        case 6:
          if (item.tval == 11)
            {
              tbth = py.misc.bthb;
              tpth += wpn->tohit;
              tdam += 2;
              tdis = 35;
            }
          break;
        default:
          break;
        }
    }

  y = char_row;
  x = char_col;
  oy = y;
  ox = x;
  dist = 0;
  while (!done)
    {
      if (!move_dir (dir, &y, &x))
        {
          drop_throw (oy, ox, &item);
          break;
        }
      dist++;
      if (dist > tdis)
        {
          done = TRUE;
        }
      if (cave[y][x].fopen && !done)
        {
          if (cave[y][x].cptr > 0)
            {
              int mptr = cave[y][x].cptr;
              int mid = m_list[mptr].mptr;
              creature_type *c = &c_list[mid];
              done = TRUE;
              if (test_hit (tbth - dist, py.misc.lev, tpth, c->ac))
                {
                  vtype idesc, msg;
                  int hit_dam;
                  objdes_item (idesc, &item, FALSE);
                  sprintf (msg, "The %s hits the %s.", idesc, c->name);
                  msg_print (msg);
                  hit_dam = tot_dam (&item, tdam, c);
                  hit_dam = critical_blow (item.weight, tpth, hit_dam);
                  if (mon_take_hit (mptr, hit_dam) > 0)
                    {
                      sprintf (msg, "You have killed the %s.", c->name);
                      msg_print (msg);
                    }
                }
              else
                {
                  drop_throw (oy, ox, &item);
                }
            }
        }
      else
        {
          done = TRUE;
          drop_throw (oy, ox, &item);
        }
      oy = y;
      ox = x;
    }
}

static void
carry_floor_item (int y, int x)
{
  int t = cave[y][x].tptr;
  vtype desc, msg;

  if (t < 1 || t > MAX_TALLOC)
    {
      return;
    }
  if (t_list[t].tval == 100)
    {
      /* Gold */
      py.misc.au += t_list[t].cost;
      objdes (desc, t, TRUE);
      sprintf (msg, "You have found %s.", desc);
      msg_print (msg);
      pusht (t);
      cave[y][x].tptr = 0;
      prt_gold ();
      return;
    }
  if (t_list[t].tval >= 101)
    {
      /* Traps, doors, stairs, rubble */
      return;
    }
  if (!inven_check_weight (&t_list[t]))
    {
      msg_print ("You can't carry that much weight.");
      return;
    }
  {
    int pos = inven_carry (&t_list[t]);
    if (pos > 0)
      {
        objdes (desc, t, TRUE);
        sprintf (msg, "You have %s (%c)", desc, (char)('a' + pos - 1));
        msg_print (msg);
        pusht (t);
        cave[y][x].tptr = 0;
      }
    else
      {
        msg_print ("You can't carry that many items.");
      }
  }
}

static void
move_char (int dir)
{
  int ny, nx, t;

  if (py.flags.confused > 0 && dir != 5)
    {
      dir = randint (9);
      find_flag = FALSE;
    }
  ny = char_row;
  nx = char_col;
  if (!move_dir (dir, &ny, &nx))
    {
      free_turn_flag = TRUE;
      return;
    }
  if (cave[ny][nx].cptr > 0)
    {
      py_attack (ny, nx);
      find_flag = FALSE;
      return;
    }
  t = cave[ny][nx].tptr;
  if (!cave[ny][nx].fopen)
    {
      if (t > 0 && t_list[t].tval == 105)
        {
          msg_print ("There is a closed door there.");
        }
      else if (t > 0 && t_list[t].tval == 103)
        {
          msg_print ("There is rubble blocking your way.");
        }
      else
        {
          msg_print ("Ouch!");
        }
      find_flag = FALSE;
      free_turn_flag = TRUE;
      return;
    }
  {
    int oy = char_row, ox = char_col;
    char_row = ny;
    char_col = nx;
    if (get_panel (char_row, char_col))
      {
        move_light (oy, ox, char_row, char_col);
        prt_map ();
      }
    else
      {
        move_light (oy, ox, char_row, char_col);
        lite_spot (oy, ox);
        lite_spot (char_row, char_col);
        move_cursor (char_row, char_col);
      }
  }
  t = cave[char_row][char_col].tptr;
  if (t > 0)
    {
      if (t_list[t].tval == 101 || t_list[t].tval == 102)
        {
          hit_trap (&char_row, &char_col);
          find_flag = FALSE;
        }
      else if (t_list[t].tval < 101)
        {
          carry_floor_item (char_row, char_col);
          find_flag = FALSE;
        }
    }
  if (py.flags.blind < 1)
    {
      if (py.flags.search_flag || py.misc.fos <= 0
          || randint (py.misc.fos) == 1)
        {
          /* Exact moria.obj: passive fos or Search Mode calls search(...,
           * py.misc.srh) */
          search (char_row, char_col, py.misc.srh);
        }
    }
}

static void
update_player_timers (void)
{
  int old_food;

  turn++;
  /* Exact moria.obj dungeon() flow_step 30..44: food alerts, fainting, and
   * exact digestion */
  old_food = py.flags.food;
  if (py.flags.food < 0)
    {
      if (randint (10) == 1)
        {
          py.flags.paralysis += randint (5);
          msg_print ("You faint from the lack of food.");
          find_flag = FALSE;
        }
    }
  else if (py.flags.food < PLAYER_FOOD_FAINT)
    {
      if (randint (20) == 1)
        {
          py.flags.paralysis += randint (5);
          msg_print ("You faint from the lack of food.");
          find_flag = FALSE;
        }
    }
  else if (py.flags.food < PLAYER_FOOD_WEAK && old_food >= PLAYER_FOOD_WEAK)
    {
      msg_print ("You are getting weak from hunger.");
    }
  else if (py.flags.food < PLAYER_FOOD_ALERT && old_food >= PLAYER_FOOD_ALERT)
    {
      msg_print ("You are getting hungry.");
    }

  if (!py.flags.slow_digest)
    {
      py.flags.food -= 1;
    }
  if (py.flags.search_flag)
    {
      py.flags.food -= 1;
    }
  if (py.flags.regenerate)
    {
      py.flags.food -= 5;
    }
  if (py.flags.rest < 1)
    {
      if (py.flags.speed < 0)
        {
          int sp = py.flags.speed - 2;
          py.flags.food -= sp * sp;
        }
      else
        {
          py.flags.food -= 1;
        }
    }
  prt_hunger ();

  /* Light fuel not used in Moria 1.10 */

  /* Exact moria.obj regenhp (0x1cb19) & regenmana (0x1cb3d) */
  if (py.misc.chp < (float)py.misc.mhp && py.flags.poisoned < 1)
    {
      float pct = py.flags.regenerate ? 0.003f : 0.00075f;
      py.misc.chp += (float)py.misc.mhp * pct + 0.025f;
      if (py.misc.chp > (float)py.misc.mhp)
        {
          py.misc.chp = (float)py.misc.mhp;
        }
      prt_hp ();
    }
  if (py.misc.cmana < (float)py.misc.mana)
    {
      float mpct = py.flags.regenerate ? 0.005f : 0.0025f;
      py.misc.cmana += (float)py.misc.mana * mpct + 0.005f;
      if (py.misc.cmana > (float)py.misc.mana)
        {
          py.misc.cmana = (float)py.misc.mana;
        }
      prt_mana ();
    }

  /* Timed status effects */
  if (py.flags.blind > 0)
    {
      py.flags.blind--;
      if (py.flags.blind == 0)
        {
          prt_blind ();
          msg_print ("The veil of darkness lifts.");
          move_light (char_row, char_col, char_row, char_col);
        }
    }
  if (py.flags.confused > 0)
    {
      py.flags.confused--;
      if (py.flags.confused == 0)
        {
          prt_confused ();
          msg_print ("You feel less confused now.");
        }
    }
  if (py.flags.afraid > 0)
    {
      if (py.flags.hero + py.flags.shero > 0)
        {
          py.flags.afraid = 1;
        }
      py.flags.afraid--;
      if (py.flags.afraid == 0)
        {
          prt_afraid ();
          msg_print ("You feel bolder now.");
        }
    }
  if (py.flags.poisoned > 0)
    {
      int ca = con_adj ();
      py.flags.poisoned--;
      switch (ca)
        {
        case -4:
          take_hit (4, "poison.");
          break;
        case -3:
          take_hit (3, "poison.");
          break;
        case -2:
        case -1:
          take_hit (2, "poison.");
          break;
        case 0:
        case 1:
          take_hit (1, "poison.");
          break;
        case 2:
        case 3:
          if ((turn % 2) == 0)
            take_hit (1, "poison.");
          break;
        case 4:
        case 5:
          if ((turn % 3) == 0)
            take_hit (1, "poison.");
          break;
        case 6:
          if ((turn % 4) == 0)
            take_hit (1, "poison.");
          break;
        default:
          if (ca < -4)
            take_hit (4, "poison.");
          break;
        }
      if (py.flags.poisoned == 0)
        {
          prt_poisoned ();
          msg_print ("You feel better.");
        }
    }
  if (py.flags.fast > 0)
    {
      py.flags.fast--;
      if (py.flags.fast == 0)
        {
          change_speed (1);
          prt_speed ();
          msg_print ("You feel yourself slow down.");
        }
    }
  if (py.flags.slow > 0)
    {
      py.flags.slow--;
      if (py.flags.slow == 0)
        {
          change_speed (-1);
          prt_speed ();
          msg_print ("You feel yourself speed up.");
        }
    }
  if (py.flags.blessed > 0)
    {
      py.flags.blessed--;
      if (py.flags.blessed == 0)
        {
          calc_bonuses ();
          prt_ac ();
        }
    }
  if (py.flags.hero > 0)
    {
      py.flags.hero--;
      if (py.flags.hero == 0)
        {
          py.misc.mhp -= 10;
          if (py.misc.chp > (float)py.misc.mhp)
            {
              py.misc.chp = (float)py.misc.mhp;
            }
          py.misc.bth -= 12;
          py.misc.bthb -= 12;
          msg_print ("The heroism wears off.");
          prt_hp ();
        }
    }
  if (py.flags.shero > 0)
    {
      py.flags.shero--;
      if (py.flags.shero == 0)
        {
          py.misc.mhp -= 20;
          if (py.misc.chp > (float)py.misc.mhp)
            {
              py.misc.chp = (float)py.misc.mhp;
            }
          py.misc.bth -= 24;
          py.misc.bthb -= 24;
          msg_print ("The super heroism wears off.");
          prt_hp ();
        }
    }
  if (py.flags.protevil > 0)
    {
      py.flags.protevil--;
    }
  if (py.flags.invuln > 0)
    {
      py.flags.invuln--;
      if (py.flags.invuln == 0)
        {
          calc_bonuses ();
          prt_ac ();
          msg_print ("Your skin returns to normal...");
        }
    }
  if (py.flags.detect_inv > 0)
    {
      py.flags.detect_inv--;
    }
  if (py.flags.image > 0)
    {
      py.flags.image--;
    }
  if (py.flags.resist_heat > 0)
    {
      py.flags.resist_heat--;
    }
  if (py.flags.resist_cold > 0)
    {
      py.flags.resist_cold--;
    }
  if (py.flags.teleport && randint (100) == 1)
    {
      teleport (40);
    }

  /* Exact moria.obj operating-hours check every 100 turns */
  if (!wizard1 && (turn % 100) == 1)
    {
      if (!check_time ())
        {
          if (closing_flag > 4)
            {
              py.flags.search_flag = FALSE;
              py.flags.rest = 0;
              prt_state ();
              find_flag = FALSE;
              msg_print ("The gates to Moria are now closed.");
              msg_print (" ");
              while (!save_char ())
                {
                }
              exit_game ();
              exit (0);
            }
          else
            {
              py.flags.search_flag = FALSE;
              py.flags.rest = 0;
              prt_state ();
              find_flag = FALSE;
              closing_flag++;
              msg_print ("The gates to Moria are closing...");
              msg_print ("Please finish up or save your game.");
              msg_print (" ");
            }
        }
    }

  /* Exact moria.obj wandering monster spawn: randint(150)==1, distance 20 */
  if (randint (150) == 1)
    {
      alloc_monster (floor_set, 1, MAX_SIGHT, FALSE);
    }
}

void
dungeon (void)
{
  char cmd;
  int t;

  moria_flag = FALSE;
  find_flag = FALSE;
  draw_cave ();

  while (!moria_flag && !death)
    {
      free_turn_flag = FALSE;
      check_view ();
      move_cursor (char_row, char_col);

      if (py.flags.paralysis > 0)
        {
          py.flags.paralysis--;
          update_player_timers ();
          creatures (TRUE);
          continue;
        }
      if (py.flags.rest > 0)
        {
          py.flags.rest--;
          prt_state ();
          update_player_timers ();
          creatures (TRUE);
          continue;
        }

      inkey (&cmd);
      if (msg_flag)
        {
          msg_print ("");
        }

      switch (cmd)
        {
        case '1':
          move_char (1);
          break;
        case '2':
          move_char (2);
          break;
        case '3':
          move_char (3);
          break;
        case '4':
          move_char (4);
          break;
        case '5':
          break;
        case '6':
          move_char (6);
          break;
        case '7':
          move_char (7);
          break;
        case '8':
          move_char (8);
          break;
        case '9':
          move_char (9);
          break;

        case '.':
          {
            /* Exact corridor-running with automatic corner turning
             * (area_affect/pick_dir) */
            static const int opp_dir[10] = { 0, 9, 8, 7, 6, 5, 4, 3, 2, 1 };
            static const int ortho[4] = { 2, 4, 6, 8 };
            int dir, step, k, next_d, open_cnt, i, j;

            if (get_dir ("Which direction?", &dir, NULL, NULL, NULL)
                && dir != 5)
              {
                find_flag = TRUE;
                for (step = 0; step < 50 && find_flag && !moria_flag && !death;
                     step++)
                  {
                    int prev_fval = cave[char_row][char_col].fval;
                    move_char (dir);
                    if (free_turn_flag || moria_flag || death || !find_flag)
                      {
                        break;
                      }
                    update_player_timers ();
                    creatures (TRUE);
                    if (death || moria_flag)
                      {
                        break;
                      }
                    /* Stop if any monster is visible nearby or
                     * entering/leaving a room */
                    for (i = char_row - 1; i <= char_row + 1; i++)
                      {
                        for (j = char_col - 1; j <= char_col + 1; j++)
                          {
                            if (in_bounds (i, j))
                              {
                                if (cave[i][j].cptr > 0
                                    && m_list[cave[i][j].cptr].ml)
                                  {
                                    find_flag = FALSE;
                                  }
                                if (cave[i][j].tptr > 0
                                    && !(i == char_row && j == char_col))
                                  {
                                    int tv = t_list[cave[i][j].tptr].tval;
                                    if (tv == 104 || tv == 105 || tv == 107
                                        || tv == 108)
                                      {
                                        find_flag = FALSE;
                                      }
                                  }
                              }
                          }
                      }
                    if (cave[char_row][char_col].fval != prev_fval)
                      {
                        find_flag = FALSE;
                      }
                    /* In corridors: follow single bend, stop at intersections
                     */
                    if (find_flag
                        && cave[char_row][char_col].fval == corr_floor1.ftval)
                      {
                        open_cnt = 0;
                        next_d = dir;
                        for (k = 0; k < 4; k++)
                          {
                            int d2 = ortho[k];
                            int ny = char_row, nx = char_col;
                            if (d2 != opp_dir[dir] && move_dir (d2, &ny, &nx)
                                && cave[ny][nx].fopen)
                              {
                                open_cnt++;
                                next_d = d2;
                              }
                          }
                        if (open_cnt == 1)
                          {
                            dir = next_d;
                          }
                        else
                          {
                            find_flag = FALSE;
                          }
                      }
                  }
                find_flag = FALSE;
                lite_spot (char_row, char_col);
                free_turn_flag = TRUE;
              }
            else
              {
                free_turn_flag = TRUE;
              }
          }
          break;

        case '<':
          t = cave[char_row][char_col].tptr;
          if (t > 0 && t_list[t].tval == 107)
            {
              dun_level--;
              moria_flag = TRUE;
              msg_print ("You pass through a one-way door.");
            }
          else
            {
              msg_print ("I see no up staircase here.");
              free_turn_flag = TRUE;
            }
          break;

        case '>':
          t = cave[char_row][char_col].tptr;
          if (t > 0 && t_list[t].tval == 108)
            {
              dun_level++;
              moria_flag = TRUE;
              msg_print ("You pass through a one-way door.");
            }
          else
            {
              msg_print ("I see no down staircase here.");
              free_turn_flag = TRUE;
            }
          break;

        case 'A':
          abbreviations ();
          free_turn_flag = TRUE;
          break;

        case 'L':
          if (py.flags.blind > 0)
            {
              msg_print ("You can't see your map.");
            }
          else
            {
              vtype loc_buf;
              sprintf (loc_buf, "Section [%d,%d]; Location = [%d,%d]",
                       (char_row - 1) / 44 + 1, (char_col - 1) / 99 + 1,
                       char_row, char_col);
              msg_print (loc_buf);
            }
          free_turn_flag = TRUE;
          break;

        case 'P':
          if (py.flags.blind > 0)
            {
              msg_print ("You can't draw a map while blinded.");
            }
          else
            {
              print_map ();
            }
          free_turn_flag = TRUE;
          break;

        case 's':
          search (char_row, char_col, py.misc.srh);
          break;

        case 'S':
          if (py.flags.search_flag)
            {
              py.flags.search_flag = FALSE;
              change_speed (-1);
            }
          else
            {
              py.flags.search_flag = TRUE;
              change_speed (1);
            }
          prt_state ();
          free_turn_flag = TRUE;
          break;

        case 'R':
          {
            vtype rbuf;
            prt ("Rest for how long? ", msg_line, 1);
            if (get_string (rbuf, msg_line, 20, 5))
              {
                int n = atoi (rbuf);
                if (n > 0)
                  {
                    if (py.flags.search_flag)
                      {
                        py.flags.search_flag = FALSE;
                        change_speed (-1);
                      }
                    py.flags.rest = n;
                    prt_state ();
                  }
              }
            erase_line (msg_line, 1);
            free_turn_flag = TRUE;
          }
          break;

        case 'i':
        case 'e':
          {
            char ich = cmd;
            for (;;)
              {
                clear_screen (1, 1);
                if (ich == 'i' || ich == 'I')
                  {
                    if (inven_ctr == 0)
                      {
                        put_buffer ("You are not carrying anything.", 2, 1);
                      }
                    else
                      {
                        put_buffer ("You are presently carrying : ", 1, 1);
                        show_inven (1, inven_ctr);
                      }
                  }
                else
                  {
                    put_buffer ("You are presently equiped with : ", 1, 1);
                    show_equip (2);
                  }
                put_buffer (
                    "(E = equipment, I = inventory, SPACE to continue)", 24,
                    1);
                inkey (&ich);
                if (ich != 'i' && ich != 'I' && ich != 'e' && ich != 'E')
                  {
                    break;
                  }
              }
            draw_cave ();
            free_turn_flag = TRUE;
          }
          break;

        case 'b':
          {
            int j, k, bval, row, bit;
            boolean redr = FALSE;
            u32 bf;
            vtype bline;
            if (!find_range (90, 91, &j, &k))
              {
                msg_print ("You have no books.");
              }
            else if (get_item (&bval, "Which Book?", &redr, j, k))
              {
                int bclass = (inventory[bval].tval == 90) ? 2 : 3;
                if ((inventory[bval].tval == 90
                     && !class_list[py.misc.pclass].mspell)
                    || (inventory[bval].tval == 91
                        && !class_list[py.misc.pclass].pspell))
                  {
                    if (redr)
                      {
                        draw_cave ();
                      }
                    msg_print ("You do not know the language.");
                  }
                else
                  {
                    clear_screen (1, 1);
                    put_buffer (
                        "   Name                         Level  Mana   Known",
                        2, 1);
                    row = 3;
                    bf = inventory[bval].flags;
                    while (bf != 0UL && row <= 23)
                      {
                        bit = bit_pos (&bf);
                        if (bit >= 1 && bit <= MAX_SPELLS
                            && magic_spell[bclass][bit].sname[0] != '\0')
                          {
                            sprintf (bline, "%c) %-28.28s %3d    %3d   %s",
                                     (char)('a' + row - 3),
                                     magic_spell[bclass][bit].sname,
                                     magic_spell[bclass][bit].slevel,
                                     magic_spell[bclass][bit].smana,
                                     magic_spell[py.misc.pclass][bit].learned
                                         ? " TRUE"
                                         : "FALSE");
                            put_buffer (bline, row, 1);
                            row++;
                          }
                      }
                    pause_line (24);
                    draw_cave ();
                  }
              }
            else if (redr)
              {
                draw_cave ();
              }
            free_turn_flag = TRUE;
          }
          break;

        case 'w':
          wear ();
          break;
        case 't':
          takeoff ();
          break;
        case 'd':
          drop ();
          break;
        case 'f':
          throw_object ();
          break;
        case 'o':
          openobject ();
          break;
        case 'c':
          closeobject ();
          break;
        case 'D':
          disarm_trap ();
          break;
        case 'T':
          tunnel ();
          break;
        case 'l':
          look ();
          free_turn_flag = TRUE;
          break;
        case 'E':
          eat ();
          break;
        case 'q':
          quaff ();
          break;
        case 'r':
          read_scroll ();
          break;
        case 'a':
          aim ();
          break;
        case 'u':
          use ();
          break;
        case 'm':
          cast ();
          break;
        case 'p':
          pray ();
          break;

        case 'C':
          {
            char cch;
            if (get_com ("Print to file? (Y/N)", &cch))
              {
                if (cch == 'y' || cch == 'Y')
                  {
                    file_character ();
                  }
                else if (cch == 'n' || cch == 'N')
                  {
                    display_char ();
                    pause_line (24);
                    draw_cave ();
                  }
              }
            free_turn_flag = TRUE;
          }
          break;

        case 'v':
          game_version ();
          free_turn_flag = TRUE;
          break;

        case '?':
          moria_help ();
          free_turn_flag = TRUE;
          break;

        case '/':
          ident_char ();
          free_turn_flag = TRUE;
          break;

        case 18: /* ^R: Redraw the screen */
          draw_cave ();
          free_turn_flag = TRUE;
          break;

        case 13: /* ^M: Repeat last message */
          prt (old_msg, msg_line, 1);
          free_turn_flag = TRUE;
          break;

        case 16: /* ^P: Wizard password on/off */
          if (wizard1)
            {
              wizard1 = FALSE;
              wizard2 = FALSE;
              msg_print ("Wizard mode off.");
            }
          else if (check_pswd ())
            {
              msg_print ("Wizard mode on.");
            }
          free_turn_flag = TRUE;
          break;

        case 8: /* ^H: Wizard Help */
          if (wizard1)
            {
              wizard_help ();
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 1: /* ^A: Remove Curse */
          if (wizard1)
            {
              remove_curse ();
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 2: /* ^B: Cure all (exact moria.inc flow_step 185) */
          if (wizard1)
            {
              cure_blindness ();
              cure_confusion ();
              cure_poison ();
              py.flags.afraid = 0;
              prt_afraid ();
              py.stat.cstr = py.stat.str;
              py.stat.cint = py.stat.intel;
              py.stat.cwis = py.stat.wis;
              py.stat.cdex = py.stat.dex;
              py.stat.ccon = py.stat.con;
              py.stat.cchr = py.stat.chr;
              if (py.flags.slow > 1)
                {
                  py.flags.slow = 1;
                }
              if (py.flags.image > 1)
                {
                  py.flags.image = 1;
                }
              calc_bonuses ();
              prt_stat_block ();
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 4: /* ^D: Down/Up n levels */
          if (wizard1)
            {
              vtype lbuf;
              put_buffer ("Go to which level (1 - 999) ? ", 1, 1);
              if (get_string (lbuf, 1, 31, 4) && lbuf[0] != '\0')
                {
                  int lv = atoi (lbuf);
                  if (lv >= 1 && lv <= 999)
                    {
                      dun_level = lv;
                      moria_flag = TRUE;
                    }
                }
              erase_line (1, 1);
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 5: /* ^E: Change character (wizard2) */
          if (wizard2)
            {
              change_character ();
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 6: /* ^F: Mass genocide (wizard2) */
          if (wizard2)
            {
              mass_genocide ();
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 7: /* ^G: Allocate treasures (wizard2, exact moria.obj 0x2b98b) */
          if (wizard2)
            {
              alloc_object (floor_set, 5, 10);
              draw_cave ();
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 9: /* ^I: Identify */
          if (wizard1)
            {
              ident_spell ();
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 10: /* ^J: Gain experience (wizard2) */
          if (wizard2)
            {
              py.misc.exp += (py.misc.exp > 0) ? py.misc.exp : 100;
              gain_level ();
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 11: /* ^K: Summon monster (wizard2) */
          if (wizard2)
            {
              summon_monster (char_row, char_col, FALSE);
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 12: /* ^L: Wizard light */
          if (wizard1)
            {
              wizard_light ();
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 14: /* ^N: Print monster dictionary */
          if (wizard1)
            {
              print_monsters ();
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 20: /* ^T: Teleport player */
          if (wizard1)
            {
              teleport (100);
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 22: /* ^V: Restore lost character */
          if (wizard1)
            {
              restore_char ();
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 23: /* ^W: Wizard create object (wizard2) */
          if (wizard2)
            {
              wizard_create ();
              draw_cave ();
            }
          else
            {
              put_buffer ("Invalid command...", 1, 1);
            }
          free_turn_flag = TRUE;
          break;

        case 26: /* ^Z: Save game and exit */
          if (save_char ())
            {
              exit_game ();
            }
          free_turn_flag = TRUE;
          break;

        case 25: /* ^Y: Exit the game */
          {
            char qch;
            if (get_com ("Quit? (Y/N)", &qch) && (qch == 'y' || qch == 'Y'))
              {
                clear_screen (1, 1);
                exit_game ();
                exit (0);
              }
            free_turn_flag = TRUE;
          }
          break;

        default:
          put_buffer ("Invalid command...", 1, 1);
          msg_flag = TRUE;
          free_turn_flag = TRUE;
          break;
        }

      if (!free_turn_flag && !moria_flag && !death)
        {
          update_player_timers ();
          creatures (TRUE);
        }
    }
}
