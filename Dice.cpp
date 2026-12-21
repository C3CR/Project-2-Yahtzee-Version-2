// File: Dice.cpp   Purpose: Dice class implementation
#include <iostream>
#include <iomanip>
#include "Dice.h"
using namespace std;

Dice::Dice(){
    nDice=NDICE;
    die=new Die[nDice];                        //Array of objects, default ctor
}

Dice::Dice(const int vals[],int n){
    nDice=(n>0)?n:NDICE;
    die=new Die[nDice];
    for(int i=0;i<nDice;i++) die[i].setVal(vals[i]);
}

//New array, then copy every Die, so two cups never share memory
Dice::Dice(const Dice &obj){
    nDice=obj.nDice;
    die=new Die[nDice];
    for(int i=0;i<nDice;i++) die[i]=obj.die[i];
}

Dice::~Dice(){
    delete []die;
}

Dice &Dice::operator=(const Dice &rhs){
    if(this!=&rhs){
        delete []die;
        nDice=rhs.nDice;
        die=new Die[nDice];
        for(int i=0;i<nDice;i++) die[i]=rhs.die[i];
    }
    return *this;
}

int Dice::operator[](int i) const{
    if(i<0||i>=nDice) return 0;                //Bad position, no face
    return die[i].getVal();
}

void Dice::roll(){
    for(int i=0;i<nDice;i++) die[i].roll();    //Held dice skip themselves
}

void Dice::rlsAll(){
    for(int i=0;i<nDice;i++) die[i].setHld(false);
}

//pos is 1-5, as the player sees it
void Dice::toggle(int pos){
    if(pos>=1&&pos<=nDice) die[pos-1].toggle();
}

bool Dice::allHld() const{
    for(int i=0;i<nDice;i++)
        if(!die[i].isHeld()) return false;
    return true;
}

//Hold only the dice that show face f (used by the computer player)
void Dice::hldFce(int f){
    for(int i=0;i<nDice;i++) die[i].setHld(die[i].getVal()==f);
}

//fq has 7 slots, slot 0 unused
void Dice::freq(int fq[]) const{
    for(int f=0;f<=Die::SIDES;f++) fq[f]=0;
    for(int i=0;i<nDice;i++) fq[die[i].getVal()]++;
}

int Dice::sum() const{
    int tot=0;
    for(int i=0;i<nDice;i++) tot+=die[i].getVal();
    return tot;
}

bool Dice::isYhtz() const{
    for(int i=1;i<nDice;i++)
        if(die[i].getVal()!=die[0].getVal()) return false;
    return true;
}

//true if at least len faces in a row are showing (straights)
bool Dice::hasRun(int len) const{
    int fq[Die::SIDES+1];
    freq(fq);
    int run=0,best=0;
    for(int f=1;f<=Die::SIDES;f++)
    {
        if(fq[f]>0)
        {
            run++;
            if(run>best) best=run;
        }
        else run=0;
    }
    return best>=len;
}

void Dice::show() const
{
    cout<<"  Position:";
    for(int i=0;i<nDice;i++) cout<<setw(5)<<i+1;
    cout<<"\n  Value:   ";
    for(int i=0;i<nDice;i++) cout<<setw(5)<<die[i].getVal();
    cout<<"\n  Held:    ";
    for(int i=0;i<nDice;i++) cout<<setw(5)<<(die[i].isHeld()?"[H]":"");
    cout<<"\n";
}