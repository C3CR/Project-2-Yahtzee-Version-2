// File: Cpu.h   Purpose: Computer player that follows simple rules
#ifndef CPU_H
#define CPU_H

#include "Player.h"

class Cpu:public Player{
    private:
        int bstFce(const Dice &) const;
        int pickCat(const bool [],const int []) const;
    public:
        Cpu(string n):Player(n){}
        Turn takeTrn(Dice &,int);
        bool isCpu() const{return true;}
};

#endif /* CPU_H */