#pragma once

#include <string>
#include <fstream>
#include "sqlite3.h"
using namespace std;


extern sqlite3 *db;
extern ofstream *exportFile;
extern int savedNumber;


// SQL funkc
int print_Row(void*, int columns, char**values, char**);
int write_Row(void*, int columns, char**values, char**);
int save_Number(void*, int, char**values, char**);
bool run_Sql(string sql);
int count_Rows(string sql);
bool hero_Exists(string name);
string game_Select();
void create_Tables();



//input funkc
int read_Number(string prompt, int min, int max);
string read_Name(string prompt);
string today_Text();
string read_Date(string prompt);
string choose_Type();
string choose_Attack();


//heroes funkc
void add_Hero();
void add_ExampleHeroes();
void list_Heroes();
void delete_Hero();


//games funkc
void add_Game();
void list_Games();
void change_Game();
void delete_Game();


//statistics un export funkc
bool have_Games();
void show_Summary();
void show_HeroStatistics();
void show_BestHeroes();
void export_Games();