/*
    Project 2 - Yahtzee (Object-Oriented)
    Cesar Cervantes
    December 19, 2026
    CSC/CIS 17A: Programming Concepts and Methodology II: C++
    Purpose:  Project 1 Yahtzee rebuilt with classes (Gaddis Ch 13-16).
              2 to 4 players, each Human or Computer, 13 rounds.
              Finished games are saved to a binary file; records,
              top scores and statistics are reported from it.
*/

// System Libraries
#include <iostream>  // I/O
#include <sstream>   // stringstream for input validation
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

// User Libraries
#include "Game.h"
#include "Human.h"
#include "Cpu.h"
#include "RecFile.h"
#include "Input.h"
#include "YhtExcp.h"

// Function Prototypes
int menu();
void playOne(RecFile &);
string getName(const string &, const Game &, int);
void slfTst();

// Main
int main(int argc, char** argv)
{
    // Variables
    RecFile file("Yahtzee2.dat", "Yahtzee2.csv");
    bool done = false;
    int choice;
    string nm;


    srand(static_cast<unsigned int>(time(0)));
    cout << " Yahtzee \n"
         << "Hasbro adaptation,, 2-4 players (Human or CPU), 13 rounds \n";


    // Menu choices
    try{
        while(!done){
            choice=menu();
            switch(choice)
            {
                case 1:
                    playOne(file);
                    break;
                case 2: case 3: case 4:
                    try{
                        file.load();
                    }
                    catch(FileErr &e){
                        cout<<e.getFil()<<": "<<e.getWhy()<<"\n";
                        break;
                    }
                    if(file.getBad()>0) cout<<file.getBad()<<" damaged record(s) skipped.\n";
                    if(file.size()==0){cout<<"No games recorded yet.\n";break;}
                    if(choice==2) file.show();
                    else if(choice==3) file.topTen();
                    else
                    {
                        cout<<"Enter player name (blank for all players): ";
                        if(!getline(cin,nm)) throw InputEnd("statistics");
                        file.stats(trimStr(nm));
                        if(getChc("Export all records to CSV? (Y/N) ","YN")=='Y')
                        {
                            try{file.expCSV();}
                            catch(FileErr &e){cout<<"CSV export failed: "<<e.getWhy()<<"\n";}
                        }
                    }
                    break;
                case 9:
                    slfTst();
                    break;
                default:
                    done=true;
            }
        }
    }
    catch(InputEnd &e)
    {
        cout<<"\nInput ended at the "<<e.getWhr()<<". Any unfinished game was not saved.\n";
    }

    //Display the results
    cout<<"\nThanks for playing Yahtzee!\n";

    //Exit stage right or left!
    return 0;
}

//Show the menu and return 1-5 (9 = hidden self-test)
int menu()
{
    int choice;
    cout<<"\nMAIN MENU\n"
        <<"  1. Play Game\n"
        <<"  2. View Records\n"
        <<"  3. Top 10 Scores\n"
        <<"  4. Statistics\n"
        <<"  5. Exit\n";
    do{
        choice=getInt("Enter choice (1-5): ",1,9);
        if(choice>=6&&choice<=8) cout<<"Please enter 1, 2, 3, 4 or 5.\n";
    }while(choice>=6&&choice<=8);
    return choice;
}

//Set up the seats, play 13 rounds, show and save the results
void playOne(RecFile &file)
{
    int n;
    do{
        n=getInt("Number of players (2-4, 0 to cancel): ",0,Game::MAXPLY);
        if(n==1) cout<<"Yahtzee needs at least 2 players.\n";
    }while(n==1);
    if(n==0){cout<<"Game set-up cancelled.\n";return;}

    Game game(n,file.nextId());                //Destructor frees memory on any exit
    cout<<"\n";
    for(int s=0;s<n;s++)
    {
        string nm=getName("Name for player "+to_string(s+1)+": ",game,s);
        if(getChc("Is "+nm+" a (H)uman or (C)omputer? ","HC")=='H')
            game.addPly(s,new Human(nm));
        else game.addPly(s,new Cpu(nm));
    }
    cout<<"Players at the table: "<<Player::getN()<<"\n";
    game.play();
    game.results();
    try{
        file.save(game);
    }
    catch(FileErr &e)
    {
        cout<<"Warning: results not saved ("<<e.getFil()<<": "<<e.getWhy()<<")\n";
    }
}

//Read one non-blank, printable, unique name of at most 30 characters
string getName(const string &prm,const Game &game,int nDone){
    string line;
    while(true)
    {
        cout<<prm;
        if(!getline(cin,line)) throw InputEnd("player name");
        line=trimStr(line);
        bool good=!line.empty()&&line.length()<=static_cast<size_t>(Player::NAMSZ);
        for(size_t i=0;good&&i<line.length();i++)
            if(!isprint(static_cast<unsigned char>(line[i]))) good=false;
        if(line.empty()) cout<<"A name cannot be blank.\n";
        else if(!good) cout<<"Use 1-30 normal characters.\n";
        else if(game.nameTkn(line,nDone)) cout<<"That name is already taken.\n";
        else return line;
    }
}

//Check scoring with fixed dice (hidden menu choice 9)
void slfTst(){
    const int NCASE=16;
    const int cases[NCASE][7]={                //5 dice, category, expected
        {1,1,3,4,6,ScrCard::ACES,2},     {3,3,3,1,6,ScrCard::THREES,9},
        {2,2,2,5,6,ScrCard::THRKND,17},  {2,2,3,5,6,ScrCard::THRKND,0},
        {4,4,4,4,6,ScrCard::FRKND,22},   {4,4,4,6,6,ScrCard::FRKND,0},
        {2,2,3,3,3,ScrCard::FULLHS,25},  {5,5,5,5,5,ScrCard::FULLHS,0},
        {1,2,3,4,4,ScrCard::SMSTRT,30},  {1,2,3,5,6,ScrCard::SMSTRT,0},
        {2,3,4,5,6,ScrCard::SMSTRT,30},  {2,3,4,5,6,ScrCard::LGSTRT,40},
        {1,2,3,4,6,ScrCard::LGSTRT,0},   {6,6,6,6,6,ScrCard::YAHTZE,50},
        {6,6,6,6,5,ScrCard::YAHTZE,0},   {1,3,4,6,6,ScrCard::CHANCE,20}
    };
    int nPass=0,nTest=0;
    cout<<"\n========== SCORING SELF-TEST ==========\n";
    for(int i=0;i<NCASE;i++)
    {
        Dice dice(cases[i],Dice::NDICE);
        int got=ScrCard::calc(dice,cases[i][5]);
        bool pass=(got==cases[i][6]);
        nTest++;
        if(pass) nPass++;
        cout<<"S-"<<(i<9?"0":"")<<i+1<<"  ";
        for(int d=0;d<Dice::NDICE;d++) cout<<dice[d]<<(d<Dice::NDICE-1?",":"");
        cout<<"  "<<ScrCard::catNam(cases[i][5])<<" expected "<<cases[i][6]
            <<" got "<<got<<"  "<<(pass?"PASS":"FAIL")<<"\n";
    }

    //Upper-bonus boundary: 62 gets no bonus, 63 gets 35
    const int up62[6]={2,8,12,16,15,9};
    ScrCard c62,c63;
    for(int c=0;c<6;c++)
    {
        c62.fill(c,up62[c],false);
        c63.fill(c,c==5?10:up62[c],false);
    }
    bool p1=(c62.upBon()==0),p2=(c63.upSub()==63&&c63.upBon()==ScrCard::UPBON);
    nTest+=2; nPass+=p1+p2;
    cout<<"B-01  upper 62 -> bonus 0: "<<(p1?"PASS":"FAIL")
        <<"   upper 63 -> bonus 35: "<<(p2?"PASS":"FAIL")<<"\n";

    //Extra-Yahtzee placement
    const int four[5]={4,4,4,4,4};
    Dice dice(four,5);
    bool ok[ScrCard::NCAT],bonus;
    int pts[ScrCard::NCAT];
    ScrCard sc;
    sc.fill(ScrCard::YAHTZE,ScrCard::YHTPT,false);
    int n=sc.legal(dice,ok,pts,bonus);
    bool b2=(n==1&&ok[ScrCard::FOURS]&&pts[ScrCard::FOURS]==20&&bonus);
    sc.fill(ScrCard::FOURS,20,true);
    n=sc.legal(dice,ok,pts,bonus);
    bool b3=(n==2&&ok[ScrCard::THRKND]&&ok[ScrCard::FRKND]&&pts[ScrCard::THRKND]==20&&bonus);
    ScrCard sc0;                               //Yahtzee box scored as 0
    sc0.fill(ScrCard::YAHTZE,0,false);
    sc0.fill(ScrCard::FOURS,0,false);
    n=sc0.legal(dice,ok,pts,bonus);
    bool b4=(n==2&&ok[ScrCard::THRKND]&&ok[ScrCard::FRKND]&&!bonus);
    nTest+=3; nPass+=b2+b3+b4;
    cout<<"B-02  Fours open -> only Fours, 20 pts, +100: "<<(b2?"PASS":"FAIL")<<"\n"
        <<"B-03  Fours used -> 3K/4K at 20, +100:        "<<(b3?"PASS":"FAIL")<<"\n"
        <<"B-04  Yahtzee box 0 -> same boxes, no bonus:  "<<(b4?"PASS":"FAIL")<<"\n";

    //Class checks: exception, copy constructor, overloaded operators
    bool e1=false;
    try{sc.fill(ScrCard::FOURS,20,false);}
    catch(BadCat &e){e1=true;}
    Dice copy(dice);                           //Copy constructor
    copy.toggle(1);
    copy.roll();
    bool e2=(dice[0]==4&&dice.isYhtz());       //Original unchanged
    Human a("Ann"),b("Bob");
    bool e3=(a=="ANN")&&!(a>b);
    nTest+=3; nPass+=e1+e2+e3;
    cout<<"C-01  refilling a box throws BadCat:          "<<(e1?"PASS":"FAIL")<<"\n"
        <<"C-02  copied Dice do not share memory:        "<<(e2?"PASS":"FAIL")<<"\n"
        <<"C-03  Player == (any case) and > operators:   "<<(e3?"PASS":"FAIL")<<"\n";
    cout<<nPass<<" of "<<nTest<<" checks passed.\n";
}