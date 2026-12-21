// File: ScrCard.h   Purpose: One player's 13-box score card and the scoring rules
#ifndef SCRCARD_H
#define SCRCARD_H

#include <iostream>
#include <string>
#include "Dice.h"
using namespace std;

class ScrCard{
    public:
        enum Cat{ACES,TWOS,THREES,FOURS,FIVES,SIXES,THRKND,FRKND,
                 FULLHS,SMSTRT,LGSTRT,YAHTZE,CHANCE};
        static const int NCAT=13;              //Project 1 globals now live here
        static const int UPMIN=63;
        static const int UPBON=35;
        static const int FULLPT=25;
        static const int SMPT=30;
        static const int LGPT=40;
        static const int YHTPT=50;
        static const int YBONPT=100;
    private:
        int score[NCAT];
        bool used[NCAT];
        int yBonus;
    public:
        ScrCard();
        void clear();
        bool isUsed(int c) const{return used[c];}
        int getScr(int c) const{return score[c];}
        int getYB() const{return yBonus;}
        int upSub() const;                     //Totals are computed, not stored,
        int upBon() const;                     //so they can never be stale
        int loSub() const;
        int total() const;
        void fill(int,int,bool);               //Throws BadCat
        int legal(const Dice &,bool [],int [],bool &) const;
        static int calc(const Dice &,int);     //Static: needs no score card
        static string catNam(int);
        friend ostream &operator<<(ostream &,const ScrCard &);
};

#endif /* SCRCARD_H */