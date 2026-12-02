//input, heroes, games, statistics and export

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <ctime>
#include "sqlite3.h"
using namespace std;

//datubaze.cpp
extern sqlite3 *db;
extern ofstream *exportFile;
extern int savedNumber;

int print_Row(void*, int columns, char** values, char**);
int write_Row(void*, int columns, char** values, char**);
int save_Number(void*, int, char** values, char**);
bool run_Sql(string sql);
int count_Rows(string sql);
bool hero_Exists(string name);
string game_Select();
void create_Tables();


//===================================================
//INPUT
//===================================================

// reads number between min and max
int read_Number(string prompt, int min, int max){
    int n;
    while (true){
        cout<<prompt;
        cin>>n;
        if (cin.eof()){
            exit(0);
        }
        if (cin.fail()){
            cout<<"!!Error!!: enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        } else if (n < min || n > max){
            cout<<"!!Error!!: enter a number from "<<min<<" to "<<max<<".\n";
            cin.ignore(1000,'\n');
        } else{
            cin.ignore(1000,'\n');
            return n;
        }
    }
}

//reads name(letters, digits, space)
string read_Name(string prompt){
    string s;
    while (true){
        cout<<prompt;
        getline(cin, s);
        if (!cin){
            exit(0);
        }
        bool ok=(s.size()>=1 && s.size()<=30);
        for (char c : s){
            if (!isalnum((unsigned char)c) && c!=' ' && c!='-'){
                ok = false;
            }
        }
        if (ok){
            return s;
        }
        cout<<"\n!!Error!!: use 1-30 letters, digits, spaces.";
    }
}

//todays date as YYYY-MM-DD
string today_Text(){
    time_t now=time(nullptr);
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", localtime(&now));
    return buffer;
}

//reads date, Enter = today
//ai assisted
string read_Date(string prompt){
    string s;
    while (true){
        cout<<prompt;
        getline(cin, s);
        if (!cin){
            exit(0);
        }
        if (s.empty()){
            return today_Text();
        }

        // 4 cipari - 2 cipari - 2 cipari
        bool ok=(s.size()==10 && s[4]=='-' && s[7]=='-');
        for (int i=0; i<10 && ok; i++){
            if (i!=4 && i!=7 && !isdigit((unsigned char)s[i])){
                ok = false;
            }
        }
        if (ok){
            return s;
        }
        cout<<"\n!!Error!!: use the format YYYY-MM-DD.";
    }
}

string choose_Type(){
    cout<<"\n1) Strength  2) Agility  3) Intelligence  4) Universal";
    int t=read_Number("Attribute: ", 1, 4);
    if (t==1) return "Strength";
    if (t==2) return "Agility";
    if (t==3) return "Intelligence";
    return "Universal";
}

string choose_Attack(){
    cout<<"\n1) Melee  2) Ranged";
    int a=read_Number("Attack type: ", 1, 2);
    if (a==1) return "Melee";
    return "Ranged";
}


//===================================================
//HEROES
//===================================================

void add_Hero() {
    string name = read_Name("Hero name: ");
    if (hero_Exists(name)){
        cout<<"\n!!Error!!: this hero already exists.";
        return;
    }
    string role=read_Name("Role (e.g. Carry, Support): ");
    string type=choose_Type();
    string attack=choose_Attack();

    string sql="INSERT INTO heroes(name, role, type, attack_type) VALUES('"+ name + "', '" + role + "', '" + type + "', '" + attack + "');";
    if (run_Sql(sql)){
        cout<<"\nHero added.";
    }
}

//tes thero
void add_ExampleHeroes(){
    string sql=
        "INSERT OR IGNORE INTO heroes(name, role, type, attack_type) VALUES "
        "('Axe', 'Initiator', 'Strength', 'Melee'), "
        "('Pudge', 'Offlane', 'Strength', 'Melee'), "
        "('Juggernaut', 'Carry', 'Agility', 'Melee'), "
        "('Sniper', 'Carry', 'Agility', 'Ranged'), "
        "('Crystal Maiden', 'Support', 'Intelligence', 'Ranged'), "
        "('Lion', 'Support', 'Intelligence', 'Ranged'), "
        "('Invoker', 'Mid', 'Universal', 'Ranged'), "
        "('Dazzle', 'Support', 'Universal', 'Ranged');";
    if (run_Sql(sql)){
        cout<<"\nExample heroes added.";
    }
}

void list_Heroes(){
    cout<<"\nName | Role | Attribute | Attack";
    run_Sql("SELECT name, role, type, attack_type FROM heroes ORDER BY name;");
    cout<<"\nTotal heroes: "<< count_Rows("SELECT COUNT(*) FROM heroes;");
}

void delete_Hero(){
    string name=read_Name("Hero to delete: ");
    if (!hero_Exists(name)) {
        cout<<"\n!!Error!!: hero not found.";
        return;
    }
    string findId="(SELECT id FROM heroes WHERE name = '" + name + "' COLLATE NOCASE)";
    int games=count_Rows("SELECT COUNT(*) FROM games WHERE hero_id= " + findId + ";");
    cout<<"\nThis hero has " <<games<< " game(s), they will be deleted too.";

    // first delete games, then the hero
    run_Sql("DELETE FROM games WHERE hero_id = " + findId + ";");
    run_Sql("DELETE FROM heroes WHERE name = '" + name + "' COLLATE NOCASE;");
    cout << "\nHero deleted.";
}


//===================================================
//GAMES
//===================================================

void add_Game(){
    string hero=read_Name("Hero name: ");
    if (!hero_Exists(hero)){
        cout<<"\n!!Error!!: hero not found. Add the hero first.";
        return;
    }
    string date=read_Date("Date YYYY-MM-DD (Enter = today): ");
    int won=read_Number("Result (1 = win, 0 = loss): ", 0, 1);
    int kills=read_Number("Kills: ", 0, 200);
    int deaths=read_Number("Deaths: ", 0, 200);
    int assists=read_Number("Assists: ", 0, 300);
    int minutes=read_Number("Duration in minutes (1-300): ", 1, 300);

    // hero id is taken from heroes table with SELECT
    string sql="INSERT INTO games(hero_id, played_on, won, kills, deaths, assists, duration_min) " 
                    "SELECT id, '" + date + "', " + to_string(won) + ", " + to_string(kills) + ", "
                    + to_string(deaths) + ", " + to_string(assists) + ", " + to_string(minutes)
                    + " FROM heroes WHERE name = '" + hero + "' COLLATE NOCASE;";
    if (run_Sql(sql)){
        cout<<"\nGame added.";
    }
}

void list_Games(){
    cout<<"\nNo | Date | Hero | Result | K/D/A | Min\n";
    run_Sql(game_Select()+"ORDER BY games.played_on DESC, games.id DESC;");
}

void change_Game(){
    int number=read_Number("Number of the game to change: ", 1, 1000000);
    if (count_Rows("SELECT COUNT(*) FROM games WHERE id = " + to_string(number)+";")==0){
        cout<<"\n!!Error!!: there is no game with that number.";
        return;
    }
    int won=read_Number("New result (1 = win, 0 = loss): ", 0, 1);
    int kills=read_Number("New kills: ", 0, 200);
    int deaths=read_Number("New deaths: ", 0, 200);
    int assists=read_Number("New assists: ", 0, 300);

    string sql="UPDATE games SET won= " + to_string(won) + ", kills= " + to_string(kills)
                 + ", deaths= " + to_string(deaths) + ", assists= " + to_string(assists)
                 + " WHERE id= " + to_string(number) + ";";
    if (run_Sql(sql)){
        cout<<"\nGame changed.";
    }
}

void delete_Game(){
    int number=read_Number("Number of the game to delete: ", 1, 1000000);
    if (!run_Sql("DELETE FROM games WHERE id = " + to_string(number) + ";")){
        return;
    }
    // sqlite3_changes = how many rows were deleted
    if (sqlite3_changes(db) == 0){
        cout<<"\n!!Error!!: there is no game with that number.";
    } else {
        cout<<"\nGame deleted.";
    }
}


//===================================================
//STATISTICS
//===================================================

// false if there are no games yet
bool have_Games(){
    if (count_Rows("SELECT COUNT(*) FROM games;")==0){
        cout<<"\n!!Error!!: there are no games yet.";
        return false;
    }
    return true;
}

void show_Summary(){
    if (!have_Games()){
        return;
    }
    cout<<"\nGames | Wins | Win rate | Avg kills | Avg deaths | Avg assists\n";
    run_Sql("SELECT COUNT(*), SUM(won), "
            "CAST(ROUND(SUM(won) * 100.0 / COUNT(*)) AS INTEGER) || ' %', "
            "ROUND(AVG(kills), 1), ROUND(AVG(deaths), 1), ROUND(AVG(assists), 1) "
            "FROM games;");
    cout<<"\nTotal minutes played | Longest game\n";
    run_Sql("SELECT SUM(duration_min), MAX(duration_min) FROM games;");
}

void show_HeroStatistics(){
    if (!have_Games()){
        return;
    }
    cout<<"\nHero | Games | Wins | Win rate | KDA\n";
    //KDA
    run_Sql("SELECT heroes.name, COUNT(*), SUM(games.won), "
            "CAST(ROUND(SUM(games.won) * 100.0 / COUNT(*)) AS INTEGER) || ' %', "
            "ROUND((SUM(games.kills) + SUM(games.assists)) * 1.0 / MAX(SUM(games.deaths), 1), 2) "
            "FROM games JOIN heroes ON heroes.id = games.hero_id "
            "GROUP BY heroes.id ORDER BY heroes.name;");
}

void show_BestHeroes(){
    if (!have_Games()){
        return;
    }
    int minGames=read_Number("Minimum games per hero (1-50): ", 1, 50);
    cout << "\nHero | Games | Win rate\n";
    // HAVING leaves only heroes with enough games
    run_Sql("SELECT heroes.name, COUNT(*), "
            "CAST(ROUND(SUM(games.won) * 100.0 / COUNT(*)) AS INTEGER) || ' %' "
            "FROM games JOIN heroes ON heroes.id = games.hero_id "
            "GROUP BY heroes.id HAVING COUNT(*) >= " + to_string(minGames) +
            " ORDER BY SUM(games.won) * 1.0 / COUNT(*) DESC, COUNT(*) DESC LIMIT 3;");
}

//===================================================
//EXPORT
//===================================================

//saves all games to games.csv
void export_Games(){ //AI made
    ofstream file("games.csv");
    if (!file){
        cout<<"\n!!Error!!: cannot create games.csv.";
        return;
    }
    exportFile = &file;
    file << "id,date,hero,result,kda,minutes\n";

    string sql = game_Select() + "ORDER BY games.played_on, games.id;";
    char* error = nullptr;
    int result = sqlite3_exec(db, sql.c_str(), write_Row, nullptr, &error);
    if (result != SQLITE_OK) {
        cout << "!!Error!!: " << error << "\n";
        sqlite3_free(error);
    } else {
        cout << "Saved " << count_Rows("SELECT COUNT(*) FROM games;") << " game(s) to games.csv.\n";
    }
    exportFile = nullptr;
}