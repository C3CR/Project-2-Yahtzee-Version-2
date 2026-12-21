// File: Player.h   Purpose: Data and actions shared by Human and Cpu players
#ifndef PLAYER_H
#define PLAYER_H

#include "AbsPlyr.h"
#include "ScrCard.h"

class Player:public AbsPlyr{
    protected:                                 //Derived classes use these
        string name;
        ScrCard card;                          //Aggregation: Player has a ScrCard
        int rolls;
        int nYahtz;
        bool won;
        static int nPlyrs;                     //One copy shared by all players
        void endTrn(const Turn &,const Dice &);
    public:
        static const int MAXROL=3;
        static const int NAMSZ=30;
        Player(string);
        virtual ~Player();
        string getName() const{return name;}
        const ScrCard &getCrd() const{return card;}
        int getRol() const{return rolls;}
        int getNY() const{return nYahtz;}
        bool isWon() const{return won;}
        void setWon(bool w){won=w;}
        int total() const{return card.total();}
        bool operator>(const Player &) const;  //Higher grand total
        bool operator==(const string &) const; //Same name, any case
        virtual void show() const;
        static int getN(){return nPlyrs;}      //Static member function
};

#endif /* PLAYER_H */