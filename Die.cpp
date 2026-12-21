// File: Die.cpp   Purpose: Die class implementation
#include <cstdlib>
#include "Die.h"

Die::Die(){
    val=1;
    held=false;
}

Die::Die(int v){
    setVal(v);
    held=false;
}

void Die::roll(){
    if(!held) val=rand()%SIDES+1;
}

//Reject faces that a real die cannot show
void Die::setVal(int v){
    val=(v>=1&&v<=SIDES)?v:1;
}