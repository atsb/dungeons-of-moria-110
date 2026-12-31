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
#ifndef MORIA_TYPES_H
#define MORIA_TYPES_H

#include "constants.h"

typedef unsigned char byteint;
typedef signed char bytlint;
typedef unsigned short wordint;
typedef short worlint;
typedef unsigned long u32;
typedef int boolean;

typedef char atype[17];
typedef char btype[15];
typedef char ctype[31];
typedef char dtype[6];
typedef char ntype[1025];
typedef char vtype[81];
typedef char stat_type[7];

typedef struct
{
  unsigned char bits[32];
} obj_set;

typedef struct
{
  unsigned char bits[32];
} char_set;

#define SET_IN(s, v)                                                          \
  (((unsigned)(v) < 256U)                                                     \
   && ((((s).bits[((unsigned)(v)) >> 3]) & (1U << (((unsigned)(v)) & 7U)))    \
       != 0))
#define SET_ADD(s, v)                                                         \
  do                                                                          \
    {                                                                         \
      if ((unsigned)(v) < 256U)                                               \
        (s).bits[((unsigned)(v)) >> 3]                                        \
            |= (unsigned char)(1U << (((unsigned)(v)) & 7U));                 \
    }                                                                         \
  while (0)

typedef int mm_type[6];

typedef struct
{
  int splnum;
  int splchn;
} spl_rec;

typedef spl_rec spl_type[32];

typedef struct
{
  char file_id[71];
  int seed;
} key_type;

typedef struct
{
  ctype name;
  char cchar;
  u32 cmove;
  u32 cdefense;
  wordint aaf;
  worlint sleep;
  wordint ac;
  dtype hd;
  worlint speed;
  vtype damage;
  u32 spells;
  wordint level;
  wordint mexp;
} creature_type;

typedef struct
{
  worlint fy;
  worlint fx;
  wordint mptr;
  wordint nptr;
  worlint hp;
  worlint cspeed;
  worlint csleep;
  worlint cdis;
  boolean ml;
  boolean confused;
} monster_type;

typedef struct
{
  vtype name;
  char tchar;
  int tval;
  int subval;
  dtype damage;
  int weight;
  int number;
  int tohit;
  int todam;
  int ac;
  int toac;
  int p1;
  u32 flags;
  int level;
  int cost;
} treasure_type;

typedef struct
{
  struct
  {
    vtype name;
    vtype race;
    vtype sex;
    vtype title;
    vtype tclass;
    int pclass;
    int age;
    int ht;
    int wt;
    int sc;
    int prace;
    int lev;
    int exp;
    int srh;
    int fos;
    int stl;
    int bth;
    int bthb;
    int mana;
    float cmana;
    int mhp;
    float chp;
    int au;
    int ptohit;
    int ptodam;
    int pac;
    int ptoac;
    int disarm;
    int save;
    int hitdie;
    float expfact;
  } misc;
  struct
  {
    int str;
    int cstr;
    int dex;
    int cdex;
    int con;
    int ccon;
    int intel;
    int cint;
    int wis;
    int cwis;
    int chr;
    int cchr;
  } stat;
  struct
  {
    u32 status;
    int rest;
    int blind;
    int paralysis;
    int confused;
    int food;
    int food_digested;
    int protection;
    int speed;
    int fast;
    int slow;
    int poisoned;
    int afraid;
    int image;
    int protevil;
    int invuln;
    int hero;
    int shero;
    int blessed;
    int resist_heat;
    int resist_cold;
    int detect_inv;
    boolean see_inv;
    boolean slow_digest;
    boolean teleport;
    boolean free_act;
    boolean aggravate;
    boolean no_tele;
    boolean fire_resist;
    boolean cold_resist;
    boolean acid_resist;
    boolean regenerate;
    boolean lght_resist;
    boolean ffall;
    boolean sustain_str;
    boolean sustain_int;
    boolean sustain_wis;
    boolean sustain_con;
    boolean sustain_dex;
    boolean sustain_chr;
    boolean confuse_monster;
    boolean search_flag;
  } flags;
} player_type;

typedef struct
{
  btype title;
  int exp;
} title_type;

typedef struct
{
  ctype sname;
  int slevel;
  int smana;
  int sexp;
  int sfail;
  boolean learned;
} spell_type;

typedef struct
{
  vtype trace;
  int b_exp;
  int str_adj, int_adj, wis_adj, dex_adj, con_adj, chr_adj;
  int m_str_max, f_str_max, int_max, wis_max, dex_max, con_max, chr_max;
  int b_age, m_age;
  int m_b_ht, m_m_ht, m_b_wt, m_m_wt;
  int f_b_ht, f_m_ht, f_b_wt, f_m_wt;
  int b_dis, srh, stl, fos, bth, bthb;
  boolean tclass[MAX_CLASS + 1];
} race_type;

typedef struct
{
  vtype title;
  float adj_hd;
  int mdis, msrh, mstl, mfos, mbth, mbthb, c_id;
  boolean pspell, mspell;
} class_type;

typedef struct
{
  wordint ftval;
  char ftchar;
  boolean ftopen;
} floor_type;

typedef struct
{
  boolean tl;
  boolean pl;
  boolean fm;
  worlint fval;
  char fchar;
  boolean fopen;
  worlint cptr;
  worlint tptr;
} cave_type;

#endif /* MORIA_TYPES_H */
