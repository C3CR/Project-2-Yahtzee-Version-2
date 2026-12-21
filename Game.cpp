// File: Game.cpp   Purpose: Game class implementation
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include "Game.h"
#include "YhtExcp.h"
using namespace std;

Game::Game(int n,int id){
    nPly=(n>=MINPLY&&n<=MAXPLY)?n:MINPLY;
    gameId=id;
    start=0;
    plyrs=new Player*[nPly];
    for(int s=0;s<nPly;s++) plyrs[s]=nullptr;
    rlLog=new int*[NRNDS];                     //Dynamic 2-D array from Project 1
    for(int r=0;r<NRNDS;r++){
        rlLog[r]=new int[nPly];
        for(int s=0;s<nPly;s++) rlLog[r][s]=0;
    }
}

//Release in reverse order; runs even if an exception ends the game early
Game::~Game(){
    for(int r=0;r<NRNDS;r++) delete []rlLog[r];
    delete []rlLog;
    for(int s=0;s<nPly;s++) delete plyrs[s];   //Virtual dtor picks the right one
    delete []plyrs;
}

//The Game owns the player and deletes it later
void Game::addPly(int s,Player *p){
    if(s<0||s>=nPly){delete p;return;}
    delete plyrs[s];
    plyrs[s]=p;
}

bool Game::nameTkn(const string &nm,int nDone) const{
    for(int s=0;s<nDone;s++)
        if(plyrs[s]!=nullptr&&*plyrs[s]==nm) return true;
    return false;
}

//Each player rolls one die; highest starts, tied players roll again
int Game::pickStr(){
    int *roll=new int[nPly];
    bool *inRoll=new bool[nPly];
    int high,nHigh,first=0;
    for(int s=0;s<nPly;s++) inRoll[s]=true;
    cout<<"\nRolling one die each to see who goes first...\n";
    do{
        high=0;
        nHigh=0;
        for(int s=0;s<nPly;s++){
            if(inRoll[s]){
                roll[s]=rand()%6+1;
                cout<<"  "<<plyrs[s]->getName()<<" rolls "<<roll[s]<<"\n";
                if(roll[s]>high) high=roll[s];
            }
        }
        for(int s=0;s<nPly;s++){
            if(inRoll[s]&&roll[s]==high){nHigh++;first=s;}
            else inRoll[s]=false;
        }
        if(nHigh>1) cout<<"Tie! The tied players roll again.\n";
    }while(nHigh!=1);
    delete []roll;
    delete []inRoll;
    cout<<plyrs[first]->getName()<<" goes first.\n";
    return first;
}

//13 rounds in clockwise order
void Game::play(){
    start=pickStr();
    cout<<"Order of play:";
    for(int k=0;k<nPly;k++)
        cout<<"  "<<k+1<<". "<<plyrs[(start+k)%nPly]->getName();
    cout<<"\n";
    for(int rnd=0;rnd<NRNDS;rnd++){
        cout<<"\n========== Round "<<rnd+1<<" of 13 ==========\n";
        for(int k=0;k<nPly;k++){
            int seat=(start+k)%nPly;
            Turn trn=plyrs[seat]->takeTrn(dice,rnd);   //Polymorphic call
            rlLog[rnd][seat]=trn.nRoll;
            cout<<">> "<<plyrs[seat]->getName()<<" scored "<<trn.pts
                <<" in "<<ScrCard::catNam(trn.cat);
            if(trn.bonus) cout<<"  + YAHTZEE BONUS (100)";
            cout<<"\n";
        }
    }
    findWin();
}

//Mark every player with the highest total; return that total
int Game::findWin(){
    int bst=0;
    for(int s=1;s<nPly;s++)
        if(*plyrs[s]>*plyrs[bst]) bst=s;       //Overloaded >
    int best=plyrs[bst]->total();
    for(int s=0;s<nPly;s++) plyrs[s]->setWon(plyrs[s]->total()==best);
    return best;
}

void Game::results() const{
    int nWin=0;
    cout<<"\n=========== FINAL SCORES (Game #"<<gameId<<") ===========\n";
    for(int s=0;s<nPly;s++){
        plyrs[s]->show();
        cout<<"      Upper bonus: "<<plyrs[s]->getCrd().upBon()
            <<"   GRAND TOTAL: "<<plyrs[s]->total()<<"\n\n";
    }
    cout<<left<<setw(22)<<"Player"<<right<<setw(7)<<"Upper"<<setw(7)<<"Bonus"
        <<setw(7)<<"Lower"<<setw(8)<<"YahBon"<<setw(7)<<"Total"<<"\n";
    for(int s=0;s<nPly;s++){
        const ScrCard &sc=plyrs[s]->getCrd();
        cout<<left<<setw(22)<<plyrs[s]->getName()<<right<<setw(7)<<sc.upSub()
            <<setw(7)<<sc.upBon()<<setw(7)<<sc.loSub()
            <<setw(8)<<ScrCard::YBONPT*sc.getYB()<<setw(7)<<sc.total()<<"\n";
        if(plyrs[s]->isWon()) nWin++;
    }
    cout<<"\nRolls used each round:\n  Round";
    for(int s=0;s<nPly;s++) cout<<setw(12)<<plyrs[s]->getName().substr(0,10);
    cout<<"\n";
    for(int r=0;r<NRNDS;r++){
        cout<<setw(7)<<r+1;
        for(int s=0;s<nPly;s++) cout<<setw(12)<<rlLog[r][s];
        cout<<"\n";
    }
    cout<<(nWin==1?"Winner:":"Tie between:");
    for(int s=0;s<nPly;s++)
        if(plyrs[s]->isWon()) cout<<"  "<<plyrs[s]->getName();
    cout<<"\n";
}