/*
 * Moria Version 1.10 (CAVE, 25-May-1984) - Strict ANSI C89 Curses Port
 * externs.h - External globals and strict ANSI C89 function prototypes
 */
#ifndef MORIA_EXTERNS_H
#define MORIA_EXTERNS_H

#include "types.h"

/* Global state (defined in tables.c) */
extern u32 seed, randes_seed;
extern int channel, cur_height, cur_width, dun_level, missle_ctr;
extern int msg_line, msg_flag;
extern boolean generate, death, find_flag, reset_flag, cave_flag, light_flag,
    redraw, wizard1, wizard2;
extern boolean moria_flag, free_turn_flag;
extern vtype old_msg, died_from;
extern int stat_column, turn, closing_flag;
extern u32 print_stat;
extern boolean used_line[24];
extern char password1[13], password2[13];
extern int wdata[49];
extern vtype days[8];
extern vtype MORIA_HOU, MORIA_MOR, MORIA_MAS, MORIA_TOP;
extern int max_panel_rows, max_panel_cols, quart_height, quart_width;
extern int panel_row, panel_col, panel_row_min, panel_row_max, panel_col_min,
    panel_col_max;
extern cave_type cave[MAX_HEIGHT + 1][MAX_WIDTH + 1];
extern cave_type blank_floor;
extern floor_type dopen_floor, lopen_floor, corr_floor1, corr_floor2,
    corr_floor3;
extern floor_type rock_wall1, rock_wall2, rock_wall3, boundry_wall;
extern obj_set floor_set, wall_set, pwall_set, corr_set, trap_set;
extern player_type py;
extern title_type player_title[MAX_CLASS + 1][MAX_PLAYER_LEVEL + 1];
extern dtype bare_hands;
extern int char_row, char_col, com_val, pclass;
extern vtype sex_type;
extern race_type race[MAX_RACES + 1];
extern class_type class_list[MAX_CLASS + 1];
extern int player_init[MAX_CLASS + 1][13];
extern spell_type magic_spell[MAX_CLASS + 1][MAX_SPELLS + 1];
extern treasure_type mush, blank_treasure, scare_monster, rubble, up_stair,
    down_stair;
extern treasure_type object_list[MAX_OBJECTS + 1];
extern boolean object_ident[MAX_OBJECTS + 1];
extern int t_level[MAX_OBJ_LEVEL + 1];
extern treasure_type gold_list[MAX_GOLD + 1];
extern treasure_type t_list[MAX_TALLOC + 1];
extern treasure_type inventory[INVEN_MAX + 2];
extern treasure_type inventory_init[INVEN_INIT_MAX + 1];
extern int inven_ctr, inven_weight, equip_ctr, tcptr;
extern treasure_type trap_lista[MAX_TRAPA + 1];
extern treasure_type trap_listb[MAX_TRAPB + 1];
extern treasure_type door_list[4];
extern creature_type c_list[MAX_CREATURES + 1];
extern monster_type m_list[MAX_MALLOC + 1];
extern int m_level[MAX_MONS_LEVEL + 1];
extern monster_type blank_monster;
extern int muptr, mfptr, mon_tot_mult;
extern atype colors[MAX_COLORS + 1], mushrooms[MAX_MUSH + 1],
    woods[MAX_WOODS + 1];
extern atype metals[MAX_METALS + 1], rocks[MAX_ROCKS + 1],
    amulets[MAX_AMULETS + 1];
extern dtype syllables[MAX_SYLLABLES + 1];
extern char_set vowel_set;
extern key_type key_rec;

/* io.c */
void priv_switch (int switch_val);
void no_controlz (void);
void controlz (void);
void exit_game (void);
void init_channel (void);
void clear_screen (int row, int col);
void erase_line (int row, int col);
void inkey (char *ch);
void inkey_delay (char *ch);
void inkey_exit (char *ch);
void print_ch (char ch, int row, int col);
void prt (const char *str_buff, int row, int col);
void put_buffer (const char *out_str, int row, int col);
void msg_print (const char *str_buff);
boolean get_com (const char *prompt, char *command);
boolean get_string (char *in_str, int row, int col, int slen);
boolean get_hex_val (int *hex_val, int row, int col);
boolean get_yes_no (const char *prompt);
void pause_line (int prt_line);
void get_paths (void);
int get_sys_time (void);
int get_day (void);
int get_hour (void);
void bell (void);

/* misc.c */
int randint (int maxval);
int randnor (int mean, int stand);
int bit_pos (u32 *test);
boolean in_bounds (int y, int x);
int distance (int y1, int x1, int y2, int x2);
boolean los (int y1, int x1, int y2, int x2);
int damroll (const char *dice);
int max_hp (const char *hp_str);
void sort_objects (void);
void init_m_level (void);
void init_t_level (void);
void init_passwords (void);
boolean check_pswd (void);
boolean check_time (void);
void popt (int *x);
void pusht (int x);
void popm (int *x);
void pushm (int x);
void compact_monsters (void);
void compact_treasures (void);
int next_to4 (int y, int x, obj_set group_set);
int next_to8 (int y, int x, obj_set group_set);
void place_monster (int y, int x, int z, boolean slp);
void alloc_monster (obj_set alloc_set, int num, int dis, boolean slp);
void place_object (int y, int x);
void place_gold (int y, int x);
void place_trap (int y, int x, int typ, int subval);
void alloc_object (obj_set alloc_set, int typ, int num);
void random_object (int y, int x, int num);
void summon_object (int y, int x, int num, int typ);
boolean panel_contains (int y, int x);
boolean get_panel (int y, int x);
char loc_symbol (int y, int x);
void lite_spot (int y, int x);
void move_cursor (int y, int x);
void prt_map (void);
void draw_cave (void);
void light_room (int y, int x);
void move_light (int y1, int x1, int y2, int x2);
void check_view (void);
void prt_stat_block (void);
void prt_experience (void);
void prt_level (void);
void prt_hp (void);
void prt_mana (void);
void prt_gold (void);
void prt_title (void);
void prt_stat (const char *stat_name, int stat_val, int row);
void prt_ac (void);
void prt_depth (void);
void prt_hunger (void);
void prt_blind (void);
void prt_confused (void);
void prt_afraid (void);
void prt_poisoned (void);
void prt_state (void);
void prt_speed (void);
void prt_study (void);
int cnv_stat (int stat_val, char *out_str);
int adjust_stat (int stat_val, int adj);
int de_statp (int stat);
int str_adj (void);
int int_adj (void);
int wis_adj (void);
int dex_adj (void);
int con_adj (void);
int chr_adj (void);
int tohit_adj (void);
int todam_adj (void);
int toac_adj (void);
int todis_adj (void);
int mhp_adj (void);
void gain_level (void);
void gain_ident_exp (const treasure_type *item);
void change_speed (int num);
void add_food (int num);
boolean hp_player (int num, const char *kind);
boolean cure_blindness (void);
boolean cure_poison (void);
boolean cure_confusion (void);
int weight_limit (void);
boolean inven_check_weight (const treasure_type *item);
int inven_carry (const treasure_type *item);
void inven_destroy (int item_val);
void inven_drop (int item_val, int y, int x);
void show_inven (int r1, int r2);
void show_equip (int r1);
boolean get_item (int *com_val_out, const char *pmt, boolean *redraw_flag,
                  int i, int j);
boolean get_dir (const char *prompt, int *dir, int *com_val_out, int *y,
                 int *x);
boolean move_dir (int dir, int *y, int *x);
void calc_spells (int stat_val, spl_type spell, int *num);
void print_spells (spl_type spell, int num, boolean *redraw_flag);
boolean get_spell (spl_type spell, int num, int *sn, int *sc,
                   const char *prompt, boolean *redraw_flag);
void learn_spell (boolean *redraw_flag);
void learn_prayer (void);
void calc_mana (int stat_val);
void calc_hitpoints (void);
void py_bonuses (const treasure_type *tobj, int factor);
void calc_bonuses (void);
boolean find_range (int item1, int item2, int *j, int *k);
void init_inventory (void);
void put_character (void);
void put_stats (void);
void put_misc1 (void);
void put_misc2 (void);
void put_misc3 (void);
void likert (int x, int y, char *out_str);
void display_char (void);
void change_trap (int y, int x);
void take_hit (int damage, const char *hit_from);
void find_monster_name (int mptr, char *out_name, boolean capital);
boolean player_saves (void);
int movement_rate (int cspeed);
void lose_exp (int amount);
boolean inc_stat (int stat_idx);
boolean res_stat (int stat_idx);
void lose_str (void);
void lose_int (void);
void lose_wis (void);
void lose_dex (void);
void lose_con (void);
void lose_chr (void);
void summon_monster (int y, int x, boolean slp);
void summon_undead (int y, int x);
int attack_blows (int weight, int *wtohit);
void fire_dam (int dam, const char *kb_str);
void cold_dam (int dam, const char *kb_str);
void light_dam (int dam, const char *kb_str);
void acid_dam (int dam, const char *kb_str);
void poison_gas (int dam, const char *kb_str);
void corrode_gas (const char *kb_str);
void inven_damage (int typ, int perc);
void print_monsters (void);

/* desc.c */
void magic_init (u32 rseed);
void objdes (char *out_val, int ptr, boolean pref);
void objdes_item (char *out_val, const treasure_type *item, boolean pref);
void identify (int tval, int subval);
void known1 (char *object_str);
void known2 (char *object_str);
void unmagic_name (char *object_str);
void title_string (char *out_str);
void magic_treasure (int x, int level);

/* create.c */
void create_character (void);

/* generate.c */
void generate_cave (void);

/* files.c */
void intro (char *finam);
void print_map (void);
void file_character (void);

/* help.c */
void ident_char (void);
void moria_help (void);
void abbreviations (void);
void wizard_help (void);

/* wizard.c */
void game_version (void);
void wizard_light (void);
void change_character (void);
void wizard_create (void);

/* death.c */
void upon_death (void);

/* save.c */
boolean save_char (void);
boolean get_char (const char *fnam);
void restore_char (void);

/* creature.c */
void creatures (boolean attack);
void update_mon (int monptr);
int mon_take_hit (int monptr, int dam);
void monster_death (int y, int x, u32 flags);
void delete_monster (int j);
void fix1_delete_monster (int j);
void fix2_delete_monster (int j);

/* spells.c */
boolean light_area (int y, int x);
boolean unlight_area (int y, int x);
boolean map_area (void);
boolean detect_sdoor (void);
boolean detect_trap (void);
boolean detect_treasure (void);
boolean detect_object (void);
boolean detect_monsters (void);
boolean detect_evil (void);
boolean detect_invisible (void);
void teleport (int dis);
void teleport_to (int ny, int nx);
boolean probe_monster (int dir, int y, int x);
void breath (int typ, int y, int x, int dam_hp, const char *ddesc);
boolean fire_bolt (int typ, int dir, int y, int x, int dam,
                   const char *bolt_typ);
boolean fire_ball (int typ, int dir, int y, int x, int dam_hp,
                   const char *descrip);
boolean ident_spell (void);
boolean enchant (int *plusses);
boolean hp_monster (int dir, int y, int x, int dam);
boolean sleep_monster (int dir, int y, int x);
boolean sleep_monsters1 (int y, int x);
boolean sleep_monsters2 (void);
boolean confuse_monster (int dir, int y, int x);
boolean td_destroy (void);
boolean td_destroy2 (int dir, int y, int x);
boolean poly_monster (int dir, int y, int x);
boolean build_wall (int dir, int y, int x);
boolean clone_monster (int dir, int y, int x);
boolean teleport_monster (int dir, int y, int x);
boolean disarm_all (int dir, int y, int x);
boolean light_line (int dir, int y, int x);
boolean starlite (int y, int x);
boolean drain_life (int dir, int y, int x);
boolean speed_monster (int dir, int y, int x, int spd);
boolean speed_monsters (int spd);
boolean wall_to_mud (int dir, int y, int x);
boolean destroy_area (int y, int x);
boolean dispel_creature (u32 cflag, int damage);
boolean turn_undead (void);
boolean recharge (int num);
boolean aggravate_monster (int dis_affect);
boolean trap_creation (void);
boolean door_creation (void);
boolean warding_glyph (void);
boolean create_food (void);
boolean remove_curse (void);
boolean bless (int amount);
boolean protect_evil (void);
boolean earthquake (void);
boolean genocide (void);
boolean mass_genocide (void);
boolean mass_poly (void);

/* eat.c, potions.c, scrolls.c, wands.c, staffs.c, magic.c, prayer.c */
void eat (void);
void quaff (void);
void read_scroll (void);
void aim (void);
void use (void);
void cast (void);
void pray (void);

/* moria.c */
void dungeon (void);
void py_attack (int y, int x);
int tot_dam (const treasure_type *item, int tdam,
             const creature_type *monster);
boolean test_hit (int bth, int level, int pth, int ac);
int critical_blow (int weight, int plus, int dam);
void hit_trap (int *y, int *x);
void search (int y, int x, int chance);
void look (void);
void openobject (void);
void closeobject (void);
void disarm_trap (void);
void tunnel (void);
void wear (void);
void takeoff (void);
void drop (void);
void throw_object (void);

/* main.c */
void cave_main (void);

#endif /* MORIA_EXTERNS_H */
