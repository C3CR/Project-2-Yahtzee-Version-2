// File: Die.h   Purpose: One six-sided die (was struct Dice in Project 1)
#ifndef DIE_H
#define DIE_H

class Die{
    private:
        int val;
        bool held;
    public:
        static const int SIDES=6;
        Die();
        Die(int);                              //Overloaded: start on a face
        void roll();
        void setVal(int);
        int getVal() const{return val;}        //Inline accessors
        bool isHeld() const{return held;}
        void setHld(bool h){held=h;}           //Inline mutator
        void toggle(){held=!held;}
};

#endif /* DIE_H */