// File: Cpu.cpp   Purpose: Cpu class implementation
#include "Cpu.h"

//Keep the most common face, reroll the rest, stop early on a big score
Turn Cpu::takeTrn(Dice &dice,int rnd){
    Turn trn={0,-1,0,false};
    bool ok[ScrCard::NCAT];
    int pts[ScrCard::NCAT];
    bool bonus=false;

    cout<<"\n--- Round "<<rnd+1<<": "<<name<<"'s turn (CPU) ---\n";
    dice.rlsAll();
    while(true){
        dice.roll();
        trn.nRoll++;
        cout<<"Roll "<<trn.nRoll<<": ";
        for(int i=0;i<dice.size();i++) cout<<dice[i]<<" ";
        cout<<"\n";
        card.legal(dice,ok,pts,bonus);
        int best=pickCat(ok,pts);
        if(trn.nRoll==MAXROL||pts[best]>=ScrCard::FULLPT) break;
        dice.hldFce(bstFce(dice));
    }
    trn.cat=pickCat(ok,pts);
    trn.pts=pts[trn.cat];
    trn.bonus=bonus;
    endTrn(trn,dice);
    return trn;
}

//Face that shows most often (ties go to the higher face)
int Cpu::bstFce(const Dice &dice) const{
    int fq[Die::SIDES+1];
    dice.freq(fq);
    int best=Die::SIDES;
    for(int f=Die::SIDES;f>=1;f--)
        if(fq[f]>fq[best]) best=f;
    return best;
}

//Best weighted points; if every choice is 0, zero out the least valuable open box
int Cpu::pickCat(const bool ok[],const int pts[]) const{
    const int dump[ScrCard::NCAT]={ScrCard::ACES,ScrCard::TWOS,ScrCard::YAHTZE,
        ScrCard::LGSTRT,ScrCard::THREES,ScrCard::FRKND,ScrCard::SMSTRT,
        ScrCard::FULLHS,ScrCard::FOURS,ScrCard::THRKND,ScrCard::FIVES,
        ScrCard::SIXES,ScrCard::CHANCE};
    int best=-1,bstWt=0;
    for(int c=0;c<ScrCard::NCAT;c++){
        if(!ok[c]||pts[c]==0) continue;
        int wt=pts[c];
        if(c==ScrCard::CHANCE) wt-=15;         //Save Chance for a bad roll
        if(c<=ScrCard::SIXES&&pts[c]>=3*(c+1)) wt+=10;  //On pace for the bonus
        if(best==-1||wt>bstWt){best=c;bstWt=wt;}
    }
    if(best!=-1) return best;
    for(int i=0;i<ScrCard::NCAT;i++)
        if(ok[dump[i]]) return dump[i];
    return 0;
}