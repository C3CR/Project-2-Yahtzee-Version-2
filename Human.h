// File: Human.h   Purpose: Player whose choices come from the keyboard
#ifndef HUMAN_H
#define HUMAN_H

#include "Player.h"

class Human:public Player{
    private:
        bool hold(Dice &);
        int chsCat(const bool [],const int []);
    public:
        Human(string n):Player(n){}            //Calls the base constructor
        Turn takeTrn(Dice &,int);
        bool isCpu() const{return false;}
};

#endif /* HUMAN_H */