// File: Dice.h   Purpose: The cup of 5 dice, holds a dynamic array of Die objects
#ifndef DICE_H
#define DICE_H

#include "Die.h"

class Dice{
    private:
        Die *die;                              //Aggregation: Dice has Die objects
        int nDice;
    public:
        static const int NDICE=5;
        Dice();
        Dice(const int [],int);                //Fixed faces, used by the self-test
        Dice(const Dice &);                    //Copy constructor (deep copy)
        ~Dice();
        Dice &operator=(const Dice &);
        int operator[](int) const;             //dice[i] gives the face of die i
        int size() const{return nDice;}
        void roll();
        void rlsAll();
        void toggle(int);
        bool allHld() const;
        void hldFce(int);
        void freq(int []) const;
        int sum() const;
        bool isYhtz() const;
        bool hasRun(int) const;
        void show() const;
};

#endif /* DICE_H */