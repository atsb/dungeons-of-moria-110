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
/*
 * save.c - Portable exact moria.obj encrypted ASCII save, load, and restore
 *          (proc_146f2, proc_14774, proc_147bc, proc_14850, proc_149ab,
 *           proc_16b57, proc_180e6)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "externs.h"

#define SAVE_ID_LEN 70
#define MASTER_SEED 889117UL
#define HEADER_SEED 802194UL
#define REC_BUF_SIZE 4096

static void
data_exception (void)
{
  /* Exact moria.obj proc_146f2 */
  clear_screen (1, 1);
  prt ("Data Corruption Error.", 1, 1);
  prt ("", 2, 1);
  pause_line (24);
  exit_game ();
}

static void
xor_cipher (unsigned char *buf, int len)
{
  /* Exact moria.obj proc_14774: XOR each byte with (randint(256) - 1) */
  int i;

  for (i = 0; i < len; i++)
    {
      buf[i] = (unsigned char)(buf[i] ^ (unsigned char)(randint (256) - 1));
    }
}

static unsigned long
line_checksum (const char *s, int len)
{
  /* Exact moria.obj proc_147bc / proc_14850 checksum: sum(byte + 1-based pos)
   */
  unsigned long sum = 0UL;
  int i;

  for (i = 0; i < len; i++)
    {
      sum += (unsigned long)(unsigned char)s[i] + (unsigned long)(i + 1);
    }
  return sum;
}

static int
encrypt_record (const char *plain, unsigned char *out, int out_cap)
{
  /* Exact moria.obj proc_147bc: prepend checksum + ' ', then xor_cipher */
  int plen = (int)strlen (plain);
  unsigned long sum = line_checksum (plain, plen);
  int total;

  if (plen + 32 >= out_cap)
    {
      return -1;
    }
  sprintf ((char *)out, "%lu %s", sum, plain);
  total = (int)strlen ((char *)out);
  xor_cipher (out, total);
  return total;
}

static boolean
decrypt_record (unsigned char *buf, int len, char *plain, int plain_cap)
{
  /* Exact moria.obj proc_14850: xor_cipher, split checksum + ' ', verify */
  unsigned long expected = 0UL;
  unsigned long actual;
  char *sp;
  int plen;

  if (len <= 0 || len >= REC_BUF_SIZE)
    {
      return FALSE;
    }
  xor_cipher (buf, len);
  buf[len] = '\0';
  sp = strchr ((char *)buf, ' ');
  if (sp == NULL)
    {
      return FALSE;
    }
  *sp = '\0';
  if (sscanf ((char *)buf, "%lu", &expected) != 1)
    {
      return FALSE;
    }
  sp++;
  plen = (int)strlen (sp);
  if (plen >= plain_cap)
    {
      return FALSE;
    }
  actual = line_checksum (sp, plen);
  if (actual != expected)
    {
      return FALSE;
    }
  memcpy (plain, sp, (size_t)plen + 1);
  return TRUE;
}

static boolean
write_rec (FILE *fp, const char *plain)
{
  unsigned char buf[REC_BUF_SIZE];
  unsigned char hdr[2];
  int len;

  len = encrypt_record (plain, buf, sizeof (buf));
  if (len < 0)
    {
      return FALSE;
    }
  hdr[0] = (unsigned char)((len >> 8) & 0xFF);
  hdr[1] = (unsigned char)(len & 0xFF);
  if (fwrite (hdr, 1, 2, fp) != 2)
    {
      return FALSE;
    }
  if (fwrite (buf, 1, (size_t)len, fp) != (size_t)len)
    {
      return FALSE;
    }
  return TRUE;
}

static boolean
read_rec (FILE *fp, char *plain, int plain_cap)
{
  unsigned char buf[REC_BUF_SIZE];
  unsigned char hdr[2];
  int len;

  if (fread (hdr, 1, 2, fp) != 2)
    {
      return FALSE;
    }
  len = ((int)hdr[0] << 8) | (int)hdr[1];
  if (len <= 0 || len >= REC_BUF_SIZE)
    {
      return FALSE;
    }
  if (fread (buf, 1, (size_t)len, fp) != (size_t)len)
    {
      return FALSE;
    }
  return decrypt_record (buf, len, plain, plain_cap);
}

static void
encode_master_key (const char *save_id, char *hex_out)
{
  static const char hex_digits[] = "0123456789ABCDEF";
  unsigned char enc[256];
  u32 saved_seed = seed;
  int len, i;

  seed = MASTER_SEED;
  len = encrypt_record (save_id, enc, sizeof (enc));
  seed = saved_seed;
  if (len < 0)
    {
      hex_out[0] = '\0';
      return;
    }
  for (i = 0; i < len; i++)
    {
      hex_out[i * 2] = hex_digits[(enc[i] >> 4) & 0x0F];
      hex_out[i * 2 + 1] = hex_digits[enc[i] & 0x0F];
    }
  hex_out[len * 2] = '\0';
}

static boolean
master_add_key (const char *hex_key)
{
  FILE *fp;

  fp = fopen (MORIA_MAS, "a");
  if (fp == NULL)
    {
      return FALSE;
    }
  fprintf (fp, "%s\n", hex_key);
  fclose (fp);
  return TRUE;
}

static boolean
master_consume_key (const char *hex_key)
{
  FILE *fp;
  FILE *tmp;
  char line[512];
  boolean found = FALSE;
  vtype tmp_name;

  fp = fopen (MORIA_MAS, "r");
  if (fp == NULL)
    {
      return FALSE;
    }
  sprintf (tmp_name, "%s.tmp", MORIA_MAS);
  tmp = fopen (tmp_name, "w");
  if (tmp == NULL)
    {
      fclose (fp);
      return FALSE;
    }
  while (fgets (line, sizeof (line), fp) != NULL)
    {
      size_t n = strlen (line);
      while (n > 0 && (line[n - 1] == '\r' || line[n - 1] == '\n'))
        {
          line[--n] = '\0';
        }
      if (!found && strcmp (line, hex_key) == 0)
        {
          found = TRUE;
        }
      else if (n > 0)
        {
          fprintf (tmp, "%s\n", line);
        }
    }
  fclose (fp);
  fclose (tmp);
  if (found)
    {
      remove (MORIA_MAS);
      rename (tmp_name, MORIA_MAS);
    }
  else
    {
      remove (tmp_name);
    }
  return found;
}

static boolean
write_treasure (FILE *fp, const treasure_type *t)
{
  char line[256];

  if (!write_rec (fp, t->name))
    return FALSE;
  if (!write_rec (fp, t->damage))
    return FALSE;
  sprintf (line, "%d %d %d %lu %d %d %d %d %d %d %d %d %d",
           (int)(unsigned char)t->tchar, t->tval, t->subval,
           (unsigned long)t->flags, t->cost, t->weight, t->number, t->tohit,
           t->todam, t->ac, t->toac, t->p1, t->level);
  return write_rec (fp, line);
}

static boolean
read_treasure (FILE *fp, treasure_type *t)
{
  char line[256];
  int tch = 0;
  unsigned long flg = 0UL;

  *t = blank_treasure;
  if (!read_rec (fp, t->name, sizeof (t->name)))
    return FALSE;
  if (!read_rec (fp, t->damage, sizeof (t->damage)))
    return FALSE;
  if (!read_rec (fp, line, sizeof (line)))
    return FALSE;
  if (sscanf (line, "%d %d %d %lu %d %d %d %d %d %d %d %d %d", &tch,
              &t->tval, &t->subval, &flg, &t->cost, &t->weight, &t->number,
              &t->tohit, &t->todam, &t->ac, &t->toac, &t->p1, &t->level)
      != 13)
    {
      return FALSE;
    }
  t->tchar = (char)tch;
  t->flags = (u32)flg;
  return TRUE;
}

static boolean
write_character_state (FILE *fp)
{
  char line[REC_BUF_SIZE];
  int i, j, pos;

  /* Core counters */
  sprintf (line, "%lu %d %d %d %d %d %d", (unsigned long)randes_seed,
           dun_level, turn, inven_ctr, inven_weight, equip_ctr, pclass);
  if (!write_rec (fp, line))
    return FALSE;

  /* py.misc strings */
  if (!write_rec (fp, py.misc.name))
    return FALSE;
  if (!write_rec (fp, py.misc.race))
    return FALSE;
  if (!write_rec (fp, py.misc.sex))
    return FALSE;
  if (!write_rec (fp, py.misc.title))
    return FALSE;
  if (!write_rec (fp, py.misc.tclass))
    return FALSE;

  /* py.misc numerics */
  sprintf (line,
           "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %.6f %d %.6f %d %d %d "
           "%d %d %d %d %d %.6f",
           py.misc.pclass, py.misc.age, py.misc.ht, py.misc.wt, py.misc.sc,
           py.misc.prace, py.misc.lev, py.misc.exp, py.misc.srh, py.misc.fos,
           py.misc.stl, py.misc.bth, py.misc.bthb, py.misc.mana,
           (double)py.misc.cmana, py.misc.mhp, (double)py.misc.chp, py.misc.au,
           py.misc.ptohit, py.misc.ptodam, py.misc.pac, py.misc.ptoac,
           py.misc.disarm, py.misc.save, py.misc.hitdie,
           (double)py.misc.expfact);
  if (!write_rec (fp, line))
    return FALSE;

  /* py.stat */
  sprintf (line, "%d %d %d %d %d %d %d %d %d %d %d %d", py.stat.str,
           py.stat.cstr, py.stat.dex, py.stat.cdex, py.stat.con, py.stat.ccon,
           py.stat.intel, py.stat.cint, py.stat.wis, py.stat.cwis, py.stat.chr,
           py.stat.cchr);
  if (!write_rec (fp, line))
    return FALSE;

  /* py.flags (split into 2 clean ASCII lines) */
  sprintf (line, "%lu %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d "
                 "%d %d %d",
           (unsigned long)py.flags.status, py.flags.rest, py.flags.blind,
           py.flags.paralysis, py.flags.confused, py.flags.food,
           py.flags.food_digested, py.flags.protection, py.flags.speed,
           py.flags.fast, py.flags.slow, py.flags.poisoned, py.flags.afraid,
           py.flags.image, py.flags.protevil, py.flags.invuln, py.flags.hero,
           py.flags.shero, py.flags.blessed, py.flags.resist_heat,
           py.flags.resist_cold, py.flags.detect_inv);
  if (!write_rec (fp, line))
    return FALSE;

  sprintf (line,
           "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
           py.flags.see_inv, py.flags.slow_digest, py.flags.teleport,
           py.flags.free_act, py.flags.aggravate, py.flags.no_tele,
           py.flags.fire_resist, py.flags.cold_resist, py.flags.acid_resist,
           py.flags.regenerate, py.flags.lght_resist, py.flags.ffall,
           py.flags.sustain_str, py.flags.sustain_int, py.flags.sustain_wis,
           py.flags.sustain_con, py.flags.sustain_dex, py.flags.sustain_chr,
           py.flags.confuse_monster, py.flags.search_flag);
  if (!write_rec (fp, line))
    return FALSE;

  /* Inventory + Equipment slots (1..EQUIP_AUX) */
  for (i = 1; i <= EQUIP_AUX; i++)
    {
      if (!write_treasure (fp, &inventory[i]))
        return FALSE;
    }

  /* object_ident[1..MAX_OBJECTS] */
  for (i = 1; i <= MAX_OBJECTS; i++)
    {
      line[i - 1] = object_ident[i] ? '1' : '0';
    }
  line[MAX_OBJECTS] = '\0';
  if (!write_rec (fp, line))
    return FALSE;

  /* magic_spell learned flags */
  pos = 0;
  for (i = 1; i <= MAX_CLASS; i++)
    {
      for (j = 1; j <= MAX_SPELLS; j++)
        {
          line[pos++] = magic_spell[i][j].learned ? '1' : '0';
        }
    }
  line[pos] = '\0';
  if (!write_rec (fp, line))
    return FALSE;

  return TRUE;
}

static boolean
read_character_state (FILE *fp)
{
  char line[REC_BUF_SIZE];
  unsigned long rseed = 0UL, fstat = 0UL;
  double cmana_d = 0.0, chp_d = 0.0, expf_d = 1.0;
  int i, j, pos;

  if (!read_rec (fp, line, sizeof (line)))
    return FALSE;
  if (sscanf (line, "%lu %d %d %d %d %d %d", &rseed, &dun_level, &turn,
              &inven_ctr, &inven_weight, &equip_ctr, &pclass)
      != 7)
    return FALSE;
  randes_seed = (u32)rseed;

  if (!read_rec (fp, py.misc.name, sizeof (py.misc.name)))
    return FALSE;
  if (!read_rec (fp, py.misc.race, sizeof (py.misc.race)))
    return FALSE;
  if (!read_rec (fp, py.misc.sex, sizeof (py.misc.sex)))
    return FALSE;
  if (!read_rec (fp, py.misc.title, sizeof (py.misc.title)))
    return FALSE;
  if (!read_rec (fp, py.misc.tclass, sizeof (py.misc.tclass)))
    return FALSE;

  if (!read_rec (fp, line, sizeof (line)))
    return FALSE;
  if (sscanf (line,
              "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %lf %d %lf %d %d %d "
              "%d %d %d %d %d %lf",
              &py.misc.pclass, &py.misc.age, &py.misc.ht, &py.misc.wt,
              &py.misc.sc, &py.misc.prace, &py.misc.lev, &py.misc.exp,
              &py.misc.srh, &py.misc.fos, &py.misc.stl, &py.misc.bth,
              &py.misc.bthb, &py.misc.mana, &cmana_d, &py.misc.mhp, &chp_d,
              &py.misc.au, &py.misc.ptohit, &py.misc.ptodam, &py.misc.pac,
              &py.misc.ptoac, &py.misc.disarm, &py.misc.save, &py.misc.hitdie,
              &expf_d)
      != 26)
    return FALSE;
  py.misc.cmana = (float)cmana_d;
  py.misc.chp = (float)chp_d;
  py.misc.expfact = (float)expf_d;

  if (!read_rec (fp, line, sizeof (line)))
    return FALSE;
  if (sscanf (line, "%d %d %d %d %d %d %d %d %d %d %d %d", &py.stat.str,
              &py.stat.cstr, &py.stat.dex, &py.stat.cdex, &py.stat.con,
              &py.stat.ccon, &py.stat.intel, &py.stat.cint, &py.stat.wis,
              &py.stat.cwis, &py.stat.chr, &py.stat.cchr)
      != 12)
    return FALSE;

  if (!read_rec (fp, line, sizeof (line)))
    return FALSE;
  if (sscanf (line,
              "%lu %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d "
              "%d %d",
              &fstat, &py.flags.rest, &py.flags.blind, &py.flags.paralysis,
              &py.flags.confused, &py.flags.food, &py.flags.food_digested,
              &py.flags.protection, &py.flags.speed, &py.flags.fast,
              &py.flags.slow, &py.flags.poisoned, &py.flags.afraid,
              &py.flags.image, &py.flags.protevil, &py.flags.invuln,
              &py.flags.hero, &py.flags.shero, &py.flags.blessed,
              &py.flags.resist_heat, &py.flags.resist_cold,
              &py.flags.detect_inv)
      != 22)
    return FALSE;
  py.flags.status = (u32)fstat;

  if (!read_rec (fp, line, sizeof (line)))
    return FALSE;
  if (sscanf (line,
              "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
              &py.flags.see_inv, &py.flags.slow_digest, &py.flags.teleport,
              &py.flags.free_act, &py.flags.aggravate, &py.flags.no_tele,
              &py.flags.fire_resist, &py.flags.cold_resist,
              &py.flags.acid_resist, &py.flags.regenerate,
              &py.flags.lght_resist, &py.flags.ffall, &py.flags.sustain_str,
              &py.flags.sustain_int, &py.flags.sustain_wis,
              &py.flags.sustain_con, &py.flags.sustain_dex,
              &py.flags.sustain_chr, &py.flags.confuse_monster,
              &py.flags.search_flag)
      != 20)
    return FALSE;

  for (i = 1; i <= EQUIP_AUX; i++)
    {
      if (!read_treasure (fp, &inventory[i]))
        return FALSE;
    }

  if (!read_rec (fp, line, sizeof (line))
      || (int)strlen (line) != MAX_OBJECTS)
    return FALSE;
  for (i = 1; i <= MAX_OBJECTS; i++)
    {
      object_ident[i] = (line[i - 1] == '1') ? TRUE : FALSE;
    }

  if (!read_rec (fp, line, sizeof (line))
      || (int)strlen (line) != MAX_CLASS * MAX_SPELLS)
    return FALSE;
  pos = 0;
  for (i = 1; i <= MAX_CLASS; i++)
    {
      for (j = 1; j <= MAX_SPELLS; j++)
        {
          magic_spell[i][j].learned = (line[pos++] == '1') ? TRUE : FALSE;
        }
    }

  return TRUE;
}

static boolean
write_dungeon_state (FILE *fp)
{
  char line[REC_BUF_SIZE];
  int y, x, i;

  sprintf (line, "%d %d %d %d %d %d %d %d %d %d", cur_height, cur_width,
           max_panel_rows, max_panel_cols, char_row, char_col, tcptr, muptr,
           mfptr, mon_tot_mult);
  if (!write_rec (fp, line))
    return FALSE;

  /* Cave grid: 1 portable ASCII record per row */
  for (y = 1; y <= cur_height; y++)
    {
      int off = 0;
      for (x = 1; x <= cur_width; x++)
        {
          int bits = (cave[y][x].fopen ? 1 : 0) | (cave[y][x].fm ? 2 : 0)
                     | (cave[y][x].pl ? 4 : 0) | (cave[y][x].tl ? 8 : 0);
          off += sprintf (line + off, "%02X%02X%01X%03X%03X",
                          (unsigned int)(cave[y][x].fval & 0xFF),
                          (unsigned int)(unsigned char)cave[y][x].fchar,
                          (unsigned int)bits,
                          (unsigned int)(cave[y][x].cptr & 0xFFF),
                          (unsigned int)(cave[y][x].tptr & 0xFFF));
        }
      if (!write_rec (fp, line))
        return FALSE;
    }

  /* Active treasures in t_list */
  for (i = 1; i <= MAX_TALLOC; i++)
    {
      if (t_list[i].tval != 0)
        {
          sprintf (line, "%d", i);
          if (!write_rec (fp, line))
            return FALSE;
          if (!write_treasure (fp, &t_list[i]))
            return FALSE;
        }
    }
  if (!write_rec (fp, "0"))
    return FALSE;

  /* Active monsters in m_list */
  for (i = 1; i <= MAX_MALLOC; i++)
    {
      if (m_list[i].mptr != 0)
        {
          sprintf (line, "%d %d %d %d %d %d %d %d %d %d %d", i,
                   (int)m_list[i].hp, (int)m_list[i].csleep,
                   (int)m_list[i].cdis, (int)m_list[i].mptr,
                   (int)m_list[i].nptr, (int)m_list[i].cspeed,
                   (int)m_list[i].fy, (int)m_list[i].fx,
                   m_list[i].ml ? 1 : 0, m_list[i].confused ? 1 : 0);
          if (!write_rec (fp, line))
            return FALSE;
        }
    }
  if (!write_rec (fp, "0"))
    return FALSE;

  return TRUE;
}

static boolean
read_dungeon_state (FILE *fp)
{
  char line[REC_BUF_SIZE];
  int y, x, i;

  if (!read_rec (fp, line, sizeof (line)))
    return FALSE;
  if (sscanf (line, "%d %d %d %d %d %d %d %d %d %d", &cur_height, &cur_width,
              &max_panel_rows, &max_panel_cols, &char_row, &char_col, &tcptr,
              &muptr, &mfptr, &mon_tot_mult)
      != 10)
    return FALSE;
  if (cur_height < 1 || cur_height > MAX_HEIGHT || cur_width < 1
      || cur_width > MAX_WIDTH)
    return FALSE;

  for (y = 1; y <= cur_height; y++)
    {
      if (!read_rec (fp, line, sizeof (line))
          || (int)strlen (line) != cur_width * 11)
        return FALSE;
      for (x = 1; x <= cur_width; x++)
        {
          unsigned int fv = 0, fc = 0, bits = 0, cp = 0, tp = 0;
          if (sscanf (line + (x - 1) * 11, "%2X%2X%1X%3X%3X", &fv, &fc, &bits,
                      &cp, &tp)
              != 5)
            return FALSE;
          cave[y][x].fval = (worlint)fv;
          cave[y][x].fchar = (char)fc;
          cave[y][x].fopen = (bits & 1) ? TRUE : FALSE;
          cave[y][x].fm = (bits & 2) ? TRUE : FALSE;
          cave[y][x].pl = (bits & 4) ? TRUE : FALSE;
          cave[y][x].tl = (bits & 8) ? TRUE : FALSE;
          cave[y][x].cptr = (worlint)cp;
          cave[y][x].tptr = (worlint)tp;
        }
    }

  for (i = 1; i <= MAX_TALLOC; i++)
    {
      t_list[i] = blank_treasure;
    }
  for (;;)
    {
      int idx = 0;
      if (!read_rec (fp, line, sizeof (line)))
        return FALSE;
      if (sscanf (line, "%d", &idx) != 1)
        return FALSE;
      if (idx == 0)
        break;
      if (idx < 1 || idx > MAX_TALLOC)
        return FALSE;
      if (!read_treasure (fp, &t_list[idx]))
        return FALSE;
    }

  for (i = 1; i <= MAX_MALLOC; i++)
    {
      m_list[i] = blank_monster;
    }
  for (;;)
    {
      int idx = 0, hp, cslp, cdis, mptr, nptr, cspd, fy, fx, ml, conf;
      if (!read_rec (fp, line, sizeof (line)))
        return FALSE;
      if (strcmp (line, "0") == 0)
        break;
      if (sscanf (line, "%d %d %d %d %d %d %d %d %d %d %d", &idx, &hp, &cslp,
                  &cdis, &mptr, &nptr, &cspd, &fy, &fx, &ml, &conf)
          != 11)
        return FALSE;
      if (idx < 1 || idx > MAX_MALLOC)
        return FALSE;
      m_list[idx].hp = (worlint)hp;
      m_list[idx].csleep = (worlint)cslp;
      m_list[idx].cdis = (worlint)cdis;
      m_list[idx].mptr = (wordint)mptr;
      m_list[idx].nptr = (wordint)nptr;
      m_list[idx].cspeed = (worlint)cspd;
      m_list[idx].fy = (worlint)fy;
      m_list[idx].fx = (worlint)fx;
      m_list[idx].ml = ml ? TRUE : FALSE;
      m_list[idx].confused = conf ? TRUE : FALSE;
    }

  return TRUE;
}

boolean
save_char (void)
{
  /* Exact moria.obj proc_149ab */
  FILE *fp;
  vtype fname, out_val;
  char save_id[SAVE_ID_LEN + 1];
  char hex_key[256];
  char hdr_line[256];
  u32 cipher_seed;
  int i;
  boolean ok;

  prt ("Enter Filename:", msg_line, 1);
  if (!get_string (fname, msg_line, 16, 48) || fname[0] == '\0')
    {
      return FALSE;
    }

  fp = fopen (fname, "wb");
  if (fp == NULL)
    {
      sprintf (out_val, "Error creating> %s", fname);
      msg_print (out_val);
      return FALSE;
    }

  for (i = 0; i < SAVE_ID_LEN; i++)
    {
      save_id[i] = (char)(31 + randint (95));
    }
  save_id[SAVE_ID_LEN] = '\0';

  cipher_seed = (u32)get_sys_time ();
  if (cipher_seed == 0UL)
    {
      cipher_seed = 1234567UL;
    }

  encode_master_key (save_id, hex_key);
  if (!master_add_key (hex_key))
    {
      fclose (fp);
      remove (fname);
      msg_print ("Error saving character, contact MORIA Wizard.");
      return FALSE;
    }

  clear_screen (1, 1);
  prt ("Saving character...", 1, 1);

  /* Record 1: encrypted under HEADER_SEED */
  sprintf (hdr_line, "%lu %s", (unsigned long)cipher_seed, save_id);
  seed = HEADER_SEED;
  ok = write_rec (fp, hdr_line);

  /* Subsequent records: encrypted under cipher_seed */
  if (ok)
    {
      seed = cipher_seed;
      sprintf (hdr_line, "%5.2f", (double)CUR_VERSION);
      ok = write_rec (fp, hdr_line);
    }
  if (ok)
    {
      ok = write_character_state (fp);
    }
  if (ok)
    {
      ok = write_dungeon_state (fp);
    }
  fclose (fp);

  seed = (u32)get_sys_time ();
  if (seed == 0UL)
    {
      seed = 1234567UL;
    }

  if (!ok)
    {
      master_consume_key (hex_key);
      remove (fname);
      msg_print ("Error saving character, contact MORIA Wizard.");
      return FALSE;
    }

  sprintf (out_val, "Character saved. [Moria Version %5.2f]",
           (double)CUR_VERSION);
  prt (out_val, 1, 1);
  return TRUE;
}

boolean
get_char (const char *fnam)
{
  /* Exact moria.obj proc_16b57: returns generate_flag (TRUE = new dungeon) */
  FILE *fp;
  char line[REC_BUF_SIZE];
  char save_id[SAVE_ID_LEN + 1];
  char hex_key[256];
  vtype out_val;
  unsigned long cseed = 0UL;
  double ver_d = 0.0;
  char *sp;
  boolean gen_new = FALSE;

  clear_screen (1, 1);
  fp = fopen (fnam, "rb");
  if (fp == NULL)
    {
      sprintf (out_val, "Error Opening> %s", fnam);
      prt (out_val, 1, 1);
      pause_line (24);
      exit_game ();
    }

  /* Record 1: decrypt under HEADER_SEED */
  seed = HEADER_SEED;
  if (!read_rec (fp, line, sizeof (line)))
    {
      fclose (fp);
      data_exception ();
    }
  sp = strchr (line, ' ');
  if (sp == NULL || sscanf (line, "%lu", &cseed) != 1
      || (int)strlen (sp + 1) != SAVE_ID_LEN)
    {
      fclose (fp);
      data_exception ();
    }
  memcpy (save_id, sp + 1, SAVE_ID_LEN + 1);

  /* Validate & consume 70-char encrypted key in MASTER.DAT */
  encode_master_key (save_id, hex_key);
  if (!master_consume_key (hex_key))
    {
      fclose (fp);
      data_exception ();
    }

  seed = (u32)cseed;
  prt ("Restoring Character...", 1, 1);

  /* Record 2: version check */
  if (!read_rec (fp, line, sizeof (line))
      || sscanf (line, "%lf", &ver_d) != 1)
    {
      fclose (fp);
      data_exception ();
    }
  if ((float)ver_d != CUR_VERSION)
    {
      prt ("Save file is incompatable with this version.", 2, 1);
      sprintf (out_val, "  [Save file version %5.2f]", ver_d);
      prt (out_val, 3, 1);
      sprintf (out_val, "  [Moria version     %5.2f]", (double)CUR_VERSION);
      prt (out_val, 4, 1);
      prt ("Character dungeon will be thrown away, attempting to", 6, 1);
      prt ("restore character in new dungeon.", 7, 1);
      gen_new = TRUE;
      pause_line (24);
    }

  if (!read_character_state (fp))
    {
      fclose (fp);
      data_exception ();
    }

  if (!gen_new)
    {
      if (!read_dungeon_state (fp))
        {
          fclose (fp);
          data_exception ();
        }
    }

  fclose (fp);
  /* Permadeath: delete save file upon restore (exact moria.obj
   * disposition:=delete) */
  remove (fnam);

  seed = (u32)get_sys_time ();
  if (seed == 0UL)
    {
      seed = 1234567UL;
    }

  pclass = py.misc.pclass;
  calc_bonuses ();
  if (!gen_new)
    {
      panel_row_min = 0;
      panel_row_max = 0;
      panel_col_min = 0;
      panel_col_max = 0;
      panel_row = 0;
      panel_col = 0;
      get_panel (char_row, char_col);
    }
  return gen_new;
}

void
restore_char (void)
{
  /* Exact moria.obj proc_180e6 (^V) */
  FILE *fp;
  vtype fnam, out_val;
  char line[REC_BUF_SIZE];
  char save_id[SAVE_ID_LEN + 1];
  char hex_key[256];
  unsigned long cseed = 0UL;
  u32 saved_seed;
  char *sp;

  prt ("Name of file to be restored: ", 1, 1);
  if (!get_string (fnam, 1, 30, 48) || fnam[0] == '\0')
    {
      erase_line (1, 1);
      return;
    }
  fp = fopen (fnam, "rb");
  if (fp == NULL)
    {
      sprintf (out_val, "Error Opening> %s", fnam);
      msg_print (out_val);
      return;
    }
  saved_seed = seed;
  seed = HEADER_SEED;
  if (!read_rec (fp, line, sizeof (line)))
    {
      seed = saved_seed;
      fclose (fp);
      data_exception ();
    }
  seed = saved_seed;
  fclose (fp);

  sp = strchr (line, ' ');
  if (sp == NULL || sscanf (line, "%lu", &cseed) != 1
      || (int)strlen (sp + 1) != SAVE_ID_LEN)
    {
      data_exception ();
    }
  memcpy (save_id, sp + 1, SAVE_ID_LEN + 1);
  encode_master_key (save_id, hex_key);
  master_consume_key (hex_key);
  if (master_add_key (hex_key))
    {
      msg_print ("Character restored...");
    }
  else
    {
      msg_print ("Error saving character, contact MORIA Wizard.");
    }
}
