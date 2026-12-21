// File: AbsPlyr.h   Purpose: Abstract base class, what every player must do
#ifndef ABSPLYR_H
#define ABSPLYR_H

#include <string>
#include "Dice.h"
using namespace std;

//Result of one turn (same as Project 1)
struct Turn{
    int nRoll;
    int cat;
    int pts;
    bool bonus;
};

class AbsPlyr{
    public:
        virtual ~AbsPlyr(){}                   //Virtual so derived dtors run
        virtual Turn takeTrn(Dice &,int)=0;    //Pure virtual = abstract class
        virtual string getName() const=0;
        virtual bool isCpu() const=0;
};

#endif /* ABSPLYR_H */