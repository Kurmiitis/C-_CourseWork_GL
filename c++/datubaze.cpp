//database

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include "sqlite3.h"
using namespace std;

sqlite3 *db;
ofstream *exportFile=nullptr;
int savedNumber=0;

//AI assisted
//===================================================
//SQL
//===================================================

// called for every row that SELECT returns
int print_Row(void*, int columns, char** values, char**){
    for (int i=0; i<columns; i++){
        if (i>0){
            cout<<" | ";
        }
        if (values[i]==nullptr){
            cout<<"-";
        } else{
            cout<<values[i];
        }
    }
    cout<<"\n";
    return 0;
}

//same as print_Row but writes to csv
int write_Row(void*, int columns, char** values, char**){
    for (int i=0; i<columns; i++){
        if (i>0){
            *exportFile<<",";
        }
        if (values[i]!=nullptr){
            *exportFile<<values[i];
        }
    }
    *exportFile<<"\n";
    return 0;
}

//saves first column as number (for COUNT)
int save_Number(void*, int, char** values, char**){
    if (values[0]!=nullptr) {
        savedNumber=atoi(values[0]);
    }
    return 0;
}

//runs sql and prints result
bool run_Sql(string sql){
    char* error=nullptr;
    int result=sqlite3_exec(db, sql.c_str(), print_Row, nullptr, &error);
    if (result!=SQLITE_OK){
        cout<<"!!Error!!: "<<error<<"\n";
        sqlite3_free(error);
        return false;
    }
    return true;
}

//SELECT COUNT(*), returns the number
int count_Rows(string sql){
    savedNumber=0;
    sqlite3_exec(db, sql.c_str(), save_Number, nullptr, nullptr);
    return savedNumber;
}

//true if hero is in db
bool hero_Exists(string name) {
    return count_Rows("SELECT COUNT(*) FROM heroes WHERE name = '" + name + "' COLLATE NOCASE;")>0;
}

//select and export
string game_Select(){
    return "SELECT games.id, games.played_on, heroes.name, "
           "CASE WHEN games.won = 1 THEN 'WIN' ELSE 'LOSS' END, "
           "games.kills || '/' || games.deaths || '/' || games.assists, "
           "games.duration_min "
           "FROM games JOIN heroes ON heroes.id = games.hero_id ";
}

// makes tables if they dont exist
void create_Tables() {
    run_Sql("CREATE TABLE IF NOT EXISTS heroes ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "name TEXT NOT NULL UNIQUE, "
            "role TEXT NOT NULL, "
            "type TEXT NOT NULL, "
            "attack_type TEXT NOT NULL);");

    run_Sql("CREATE TABLE IF NOT EXISTS games ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "hero_id INTEGER NOT NULL REFERENCES heroes(id), "
            "played_on TEXT NOT NULL, "
            "won INTEGER NOT NULL CHECK (won IN (0, 1)), "
            "kills INTEGER NOT NULL CHECK (kills >= 0), "
            "deaths INTEGER NOT NULL CHECK (deaths >= 0), "
            "assists INTEGER NOT NULL CHECK (assists >= 0), "
            "duration_min INTEGER NOT NULL CHECK (duration_min > 0));");
}
