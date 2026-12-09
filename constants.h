//all fixed variables of the game are placed in this file 

#ifndef CONSTANTS_H //guard that if constants.h is not defined now, we should define it now
#define CONSTANTS_H

//window layout setup
const int screen_width = 1200;
const int screen_height = 640;
const int top_bar_height = 48;                  //info bar 
const int tile_size = 48;                       //one map sq is 48x48 pixels
const int map_cols = 20;                        //map is 20 sq wide 
const int map_rows = 12;                        //map is 12 sq tall
const int panel_x =  map_cols * tile_size;      //side panel starts at x = 960

//game limitations 
const int max_path_points = map_cols * map_rows; //limiting the path to be within the map
const int max_waves = 20;                        //max waves in one level
const int max_groups = 5;                        //max enemy groups in one wave
const int max_scores = 10;                       //leaderboard size 
const int level_count = 3;                       //number of available game levels 
const int max_tower_level = 3; 
const int max_game_speed = 3;

//files 
const char* const score_file = "data/scores.txt";
const char* const save_file = "data/savegame.txt";

//types of enemies and towers 
enum EnemyType {enemy_normal, enemy_fast, enemy_tank, enemy_boss};
enum TowerType {tower_arrow, tower_cannon, tower_frost, tower_sniper};
const int tower_type_count = 4;

#endif
