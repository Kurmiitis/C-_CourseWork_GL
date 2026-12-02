// Dota 2 game database
// Library: SQLite (sqlite3.h / sqlite3.c)

#include <iostream>
#include <string>
#include "sqlite3.h"
using namespace std;

//from datubaze.cpp
extern sqlite3 *db;
void create_Tables();

//funkcijas.cpp
int read_Number(string prompt, int min, int max);
void add_Hero();
void add_ExampleHeroes();
void list_Heroes();
void delete_Hero();
void add_Game();
void list_Games();
void change_Game();
void delete_Game();
void show_Summary();
void show_HeroStatistics();
void show_BestHeroes();
void export_Games();


//===================================================
//MENUS
//===================================================

void hero_Menu(){
    int choice=-1;
    while (choice!=0){
        cout<<"\n--- HEROES ---";
        cout<<"\n1) Add hero";
        cout<<"\n2) Add example heroes";
        cout<<"\n3) List all heroes";
        cout<<"\n4) Delete hero";
        cout<<"\n0) Back";
        choice=read_Number("\nChoice: ", 0, 4);

        if (choice==1){
             add_Hero();
        }
        else if (choice==2){
            add_ExampleHeroes();
        }
        else if (choice==3){
            list_Heroes();
        }
        else if (choice==4){
            delete_Hero();
        }
    }
}

void game_Menu(){
    int choice=-1;
    while (choice!=0) {
        cout<<"\n--- GAMES ---";
        cout<<"\n1) Add game";
        cout<<"\n2) List all games";
        cout<<"\n3) Change game";
        cout<<"\n4) Delete game";
        cout<<"\n0) Back";
        choice=read_Number("\nChoice: ", 0, 4);

        if (choice==1){
             add_Game();
        }
        else if (choice == 2){
            list_Games();
        }
        else if (choice == 3){
            change_Game();
        }
        else if (choice == 4){
            delete_Game();
        }
    }
}

void statistics_Menu() {
    int choice=-1;
    while (choice!=0) {
        cout<<"\n--- STATISTICS ---\n";
        cout<<"1) Summary\n";
        cout<<"2) Statistics for every hero\n";
        cout<<"3) Best heroes (top 3)\n";
        cout<<"0) Back\n";
        choice= read_Number("\nChoice: ", 0, 3);

        if (choice==1){ 
            show_Summary();
        }
        else if (choice==2){ 
            show_HeroStatistics();
        }
        else if (choice==3){ 
            show_BestHeroes();
        }
    }
}


//===================================================
//MAIN
//===================================================

int main() {//AI assisted
    //opens dota.db
    if (sqlite3_open("dota.db", &db) != SQLITE_OK) {
        cout<<"\n!!Error!!: cannot open the database.";
        return 1;
    }
    create_Tables();

    int choice = -1;
    while (choice != 0){
        cout<<"\n=== DOTA 2 JOURNAL ===";
        cout<<"\n1) Heroes";
        cout<<"\n2) Games";
        cout<<"\n3) Statistics";
        cout<<"\n4) Export games to games.csv";
        cout<<"\n0) Exit";
        choice=read_Number("\nChoice: ", 0, 4);

        if (choice==1)hero_Menu();
        else if (choice==2)game_Menu();
        else if (choice==3)statistics_Menu();
        else if(choice==4)export_Games();
    }

    sqlite3_close(db);
    return 0;
}

//Lai palaistu kodu terminālī iekopēt
// cd c++
// g++ -std=c++17 main.cpp funkcijas.cpp datubaze.cpp sqlite3.o -o dotadb.exe
// un tad ./dotadb.exe