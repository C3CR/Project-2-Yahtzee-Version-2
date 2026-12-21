// File: Human.cpp   Purpose: Human class, the Project 1 turn logic
#include <iomanip>
#include <cctype>
#include "Human.h"
#include "Input.h"
#include "YhtExcp.h"

//Up to three rolls and exactly one scoring decision
Turn Human::takeTrn(Dice &dice,int rnd){
    Turn trn={0,-1,0,false};
    bool ok[ScrCard::NCAT];
    int pts[ScrCard::NCAT];
    bool bonus=false;
    bool scrNow=false;
    char act;

    cout<<"\n--- Round "<<rnd+1<<": "<<name<<"'s turn ---\n";
    show();
    dice.rlsAll();                             //First roll uses all dice
    while(!scrNow){
        dice.roll();
        trn.nRoll++;
        cout<<"\nRoll "<<trn.nRoll<<" of 3:\n";
        dice.show();
        card.legal(dice,ok,pts,bonus);
        cout<<"Available now:";
        for(int c=0;c<ScrCard::NCAT;c++)
            if(ok[c]) cout<<"  "<<c+1<<"."<<ScrCard::catNam(c)<<"="<<pts[c];
        cout<<"\n";
        if(trn.nRoll==MAXROL) break;           //Must score now
        act=getChc("(S)core now or (R)eroll? ","SR");
        if(act=='S') break;
        while(!hold(dice)){                    //Must release at least one die
            cout<<"Release at least one die to reroll, or choose S to score.\n";
            act=getChc("(S)core now or (R)eroll? ","SR");
            if(act=='S'){scrNow=true;break;}
        }
    }
    card.legal(dice,ok,pts,bonus);             //Final dice decide the options
    trn.cat=chsCat(ok,pts);
    trn.pts=pts[trn.cat];
    trn.bonus=bonus;
    endTrn(trn,dice);
    return trn;
}

//Toggle held dice; true if at least one die is free to reroll
bool Human::hold(Dice &dice){
    string line;
    bool good;
    cout<<"Type positions (1-5) to hold/release, e.g. 1 3 5. Blank = no change.\n";
    do{
        cout<<"Hold/release: ";
        if(!getline(cin,line)) throw InputEnd("hold dice");
        good=true;
        for(size_t i=0;i<line.length();i++){
            char ch=line[i];
            if(!isspace(static_cast<unsigned char>(ch))&&(ch<'1'||ch>'5')) good=false;
        }
        if(!good) cout<<"Use only the digits 1 to 5 and spaces.\n";
    }while(!good);
    for(size_t i=0;i<line.length();i++)
        if(isdigit(static_cast<unsigned char>(line[i]))) dice.toggle(line[i]-'0');
    dice.show();
    return !dice.allHld();
}

//List legal boxes, read a choice, confirm zero entries
int Human::chsCat(const bool ok[],const int pts[]){
    while(true){
        cout<<"Open categories:\n";
        for(int c=0;c<ScrCard::NCAT;c++)
            if(ok[c]) cout<<"  "<<setw(2)<<c+1<<". "<<left<<setw(16)
                          <<ScrCard::catNam(c)<<right<<setw(3)<<pts[c]<<" points\n";
        int c=getInt("Choose a category number: ",1,13)-1;
        if(card.isUsed(c)) cout<<ScrCard::catNam(c)<<" is already filled.\n";
        else if(!ok[c]) cout<<"Extra-Yahtzee rule: that box is not allowed with this roll.\n";
        else if(pts[c]==0){
            if(getChc("This records ZERO. Are you sure? (Y/N) ","YN")=='Y') return c;
        }
        else return c;
    }
}