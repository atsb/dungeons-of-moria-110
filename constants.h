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
#ifndef MORIA_CONSTANTS_H
#define MORIA_CONSTANTS_H

#define CUR_VERSION 1.10f
#define MAX_HEIGHT 66
#define MAX_WIDTH 198
#define SCREEN_HEIGHT 22
#define SCREEN_WIDTH 66
#define MAX_OBJECTS 366
#define MAX_DUN_OBJ 363
#define MAX_OBJ_LEVEL 30
#define MAX_GOLD 10
#define MAX_TALLOC 350
#define INVEN_MAX 33
#define INVEN_INIT_MAX 22
#define MAX_TRAPA 14
#define MAX_TRAPB 15
#define MAX_CREATURES 223
#define MAX_MALLOC 250
#define MAX_MONS_LEVEL 30
#define MAX_RACES 7
#define MAX_CLASS 6
#define MAX_PLAYER_LEVEL 40
#define MAX_SPELLS 31
#define MAX_COLORS 66
#define MAX_MUSH 29
#define MAX_WOODS 41
#define MAX_METALS 22
#define MAX_ROCKS 52
#define MAX_AMULETS 39
#define MAX_SYLLABLES 153

#define PLAYER_FOOD_FULL 5000
#define PLAYER_FOOD_MAX 7500
#define PLAYER_FOOD_FAINT 300
#define PLAYER_FOOD_WEAK 1000
#define PLAYER_FOOD_ALERT 2000

#define EQUIP_WIELD 23
#define EQUIP_HEAD 24
#define EQUIP_NECK 25
#define EQUIP_BODY 26
#define EQUIP_ARM 27
#define EQUIP_HANDS 28
#define EQUIP_RIGHT 29
#define EQUIP_LEFT 30
#define EQUIP_FEET 31
#define EQUIP_OUTER 32
#define EQUIP_LIGHT 33
#define EQUIP_AUX 34

#define MAX_SIGHT 20

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#endif /* MORIA_CONSTANTS_H */
