// File: Game.h   Purpose: One game of Yahtzee for 2-4 players
#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Dice.h"

class Game{
    private:
        Player **plyrs;                        //Base pointers to Human/Cpu objects
        int nPly;
        int start;
        int gameId;
        Dice dice;                             //Aggregation: Game has Dice
        int **rlLog;                           //Rolls used: 13 rows x nPly columns
        int pickStr();
        int findWin();
    public:
        static const int MINPLY=2;
        static const int MAXPLY=4;
        static const int NRNDS=13;
        Game(int,int);
        ~Game();
        void addPly(int,Player *);
        bool nameTkn(const string &,int) const;
        void play();                           //May throw InputEnd
        void results() const;
        int getN() const{return nPly;}
        int getId() const{return gameId;}
        const Player &getPly(int s) const{return *plyrs[s];}
};

#endif /* GAME_H */