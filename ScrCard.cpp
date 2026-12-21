// File: ScrCard.cpp   Purpose: ScrCard class implementation
#include <iomanip>
#include "ScrCard.h"
#include "YhtExcp.h"

ScrCard::ScrCard(){
    clear();
}

void ScrCard::clear(){
    for(int c=0;c<NCAT;c++){
        score[c]=0;
        used[c]=false;
    }
    yBonus=0;
}

int ScrCard::upSub() const{
    int sum=0;
    for(int c=ACES;c<=SIXES;c++) sum+=score[c];
    return sum;
}

int ScrCard::upBon() const{
    return upSub()>=UPMIN?UPBON:0;
}

int ScrCard::loSub() const{
    int sum=0;
    for(int c=THRKND;c<=CHANCE;c++) sum+=score[c];
    return sum;
}

int ScrCard::total() const{
    return upSub()+upBon()+loSub()+YBONPT*yBonus;
}

//Commit a score; a filled box is never overwritten
void ScrCard::fill(int cat,int pts,bool bonus){
    if(cat<0||cat>=NCAT) throw BadCat(cat,"no such category");
    if(used[cat]) throw BadCat(cat,"box is already filled");
    score[cat]=pts;
    used[cat]=true;
    if(bonus) yBonus++;
}

//Normal score for one category (0 if the dice do not qualify)
int ScrCard::calc(const Dice &dice,int cat){
    int fq[Die::SIDES+1];
    dice.freq(fq);
    int sum=dice.sum();
    bool has3=false,has2=false;
    switch(cat){
        case ACES: case TWOS: case THREES:
        case FOURS: case FIVES: case SIXES:
            return (cat+1)*fq[cat+1];          //Face x count
        case THRKND:
            for(int f=1;f<=6;f++) if(fq[f]>=3) return sum;
            return 0;
        case FRKND:
            for(int f=1;f<=6;f++) if(fq[f]>=4) return sum;
            return 0;
        case FULLHS:                           //Exactly 3 + exactly 2
            for(int f=1;f<=6;f++){
                if(fq[f]==3) has3=true;
                if(fq[f]==2) has2=true;
            }
            return (has3&&has2)?FULLPT:0;
        case SMSTRT: return dice.hasRun(4)?SMPT:0;
        case LGSTRT: return dice.hasRun(5)?LGPT:0;
        case YAHTZE: return dice.isYhtz()?YHTPT:0;
        case CHANCE: return sum;
        default:     return 0;
    }
}

//Which boxes may be filled now (normal and extra-Yahtzee rules)
int ScrCard::legal(const Dice &dice,bool ok[],int pts[],bool &bonus) const{
    int sum=dice.sum();
    bonus=false;
    for(int c=0;c<NCAT;c++){
        ok[c]=!used[c];
        pts[c]=calc(dice,c);
    }
    if(dice.isYhtz()&&used[YAHTZE]){
        if(score[YAHTZE]==YHTPT) bonus=true;
        int up=dice[0]-1;                      //Matching upper box
        for(int c=0;c<NCAT;c++) ok[c]=false;
        if(!used[up]){                         //Rule 1: matching upper box
            ok[up]=true;
            pts[up]=sum;
        }
        else if(!used[THRKND]||!used[FRKND]){  //Rule 2: 3K / 4K
            if(!used[THRKND]){ok[THRKND]=true;pts[THRKND]=sum;}
            if(!used[FRKND]){ok[FRKND]=true;pts[FRKND]=sum;}
        }
        else{                                  //Rule 3: joker in the lower box
            bool lowOpn=false;
            if(!used[FULLHS]){ok[FULLHS]=true;pts[FULLHS]=FULLPT;lowOpn=true;}
            if(!used[SMSTRT]){ok[SMSTRT]=true;pts[SMSTRT]=SMPT;lowOpn=true;}
            if(!used[LGSTRT]){ok[LGSTRT]=true;pts[LGSTRT]=LGPT;lowOpn=true;}
            if(!used[CHANCE]){ok[CHANCE]=true;pts[CHANCE]=sum;lowOpn=true;}
            if(!lowOpn){                       //Only upper boxes left: zero
                for(int c=ACES;c<=SIXES;c++)
                    if(!used[c]){ok[c]=true;pts[c]=0;}
            }
        }
    }
    int n=0;
    for(int c=0;c<NCAT;c++) if(ok[c]) n++;
    return n;
}

string ScrCard::catNam(int cat){
    const string names[NCAT]={"Aces","Twos","Threes","Fours","Fives",
        "Sixes","Three of a Kind","Four of a Kind","Full House",
        "Small Straight","Large Straight","Yahtzee","Chance"};
    if(cat<0||cat>=NCAT) return "Unknown";
    return names[cat];
}

//Friend: prints the card with running subtotals
ostream &operator<<(ostream &out,const ScrCard &sc){
    for(int c=0;c<ScrCard::NCAT;c++){
        out<<"  "<<setw(2)<<c+1<<". "<<left<<setw(16)<<ScrCard::catNam(c)<<right;
        if(sc.used[c]) out<<setw(4)<<sc.score[c]<<"\n";
        else out<<setw(4)<<"--"<<"\n";
        if(c==ScrCard::SIXES){
            int up=sc.upSub();
            out<<"      Upper subtotal: "<<up<<"  (bonus at 63: needs "
               <<(up>=ScrCard::UPMIN?0:ScrCard::UPMIN-up)<<" more)\n";
        }
    }
    out<<"      Lower subtotal: "<<sc.loSub()<<"\n"
       <<"      Yahtzee bonus marks: "<<sc.yBonus<<" ("
       <<ScrCard::YBONPT*sc.yBonus<<" points)\n";
    return out;
}