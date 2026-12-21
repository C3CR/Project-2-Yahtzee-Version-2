// File: Player.cpp   Purpose: Player class implementation
#include <cctype>
#include "Player.h"

int Player::nPlyrs=0;                          //Static defined outside the class

Player::Player(string n){
    name=n.substr(0,NAMSZ);
    rolls=0;
    nYahtz=0;
    won=false;
    nPlyrs++;
}

Player::~Player(){
    nPlyrs--;
}

//Write the chosen box and update the counters (may throw BadCat)
void Player::endTrn(const Turn &trn,const Dice &dice){
    card.fill(trn.cat,trn.pts,trn.bonus);
    rolls+=trn.nRoll;
    if(dice.isYhtz()) nYahtz++;
}

bool Player::operator>(const Player &rhs) const{
    return total()>rhs.total();
}

bool Player::operator==(const string &nm) const{
    if(nm.length()!=name.length()) return false;
    for(size_t i=0;i<nm.length();i++)
        if(toupper(static_cast<unsigned char>(nm[i]))!=
           toupper(static_cast<unsigned char>(name[i]))) return false;
    return true;
}

void Player::show() const{
    cout<<"Scorecard for "<<name<<(isCpu()?" (CPU)":"")<<"\n"<<card;
}