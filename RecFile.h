// File: RecFile.h   Purpose: Binary record file, history, statistics, CSV
#ifndef RECFILE_H
#define RECFILE_H

#include <string>
#include <vector>
#include "Game.h"
using namespace std;

//One fixed-size binary record per player per game (from Project 1, + cpu)
struct GameRec{
    char name[Player::NAMSZ+1];
    int gameId;
    int nPlayers;
    int score[ScrCard::NCAT];
    int upBon;
    int yBonus;
    int total;
    int rolls;
    int nYahtz;
    int won;
    int cpu;
};

class RecFile{
    private:
        string fName;
        string csvNam;
        vector<GameRec> recs;                  //STL vector replaces new GameRec[]
        int nBad;
        bool valid(const GameRec &) const;
        GameRec mkRec(const Player &,int,int) const;
        static bool byTot(const GameRec &,const GameRec &);
        static int upOf(const GameRec &);
        static int loOf(const GameRec &);
    public:
        static const int NBIN=8;
        static const int BINWD=50;
        RecFile(string,string);
        void load();                           //Throws FileErr
        void save(const Game &);               //Throws FileErr
        int nextId();
        int size() const{return static_cast<int>(recs.size());}
        int getBad() const{return nBad;}
        void show() const;
        void topTen() const;
        void stats(const string &) const;
        void expCSV() const;                   //Throws FileErr
};

#endif /* RECFILE_H */