// File: RecFile.cpp   Purpose: RecFile class implementation
#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstring>
#include <cctype>
#include "RecFile.h"
#include "Stats.h"
#include "YhtExcp.h"

RecFile::RecFile(string f,string c){
    fName=f;
    csvNam=c;
    nBad=0;
}

int RecFile::upOf(const GameRec &r){
    int up=0;
    for(int c=ScrCard::ACES;c<=ScrCard::SIXES;c++) up+=r.score[c];
    return up;
}

int RecFile::loOf(const GameRec &r){
    int lo=0;
    for(int c=ScrCard::THRKND;c<=ScrCard::CHANCE;c++) lo+=r.score[c];
    return lo;
}

//Highest total first, used by the STL sort
bool RecFile::byTot(const GameRec &a,const GameRec &b){
    return a.total>b.total;
}

GameRec RecFile::mkRec(const Player &p,int id,int n) const{
    GameRec rec;
    memset(&rec,0,sizeof(rec));                //Zero the padding bytes too
    strncpy(rec.name,p.getName().c_str(),Player::NAMSZ);
    rec.name[Player::NAMSZ]='\0';
    rec.gameId=id;
    rec.nPlayers=n;
    for(int c=0;c<ScrCard::NCAT;c++) rec.score[c]=p.getCrd().getScr(c);
    rec.upBon=p.getCrd().upBon();
    rec.yBonus=p.getCrd().getYB();
    rec.total=p.total();
    rec.rolls=p.getRol();
    rec.nYahtz=p.getNY();
    rec.won=p.isWon()?1:0;
    rec.cpu=p.isCpu()?1:0;
    return rec;
}

//Append one record per player
void RecFile::save(const Game &g){
    ofstream file(fName.c_str(),ios::out|ios::app|ios::binary);
    if(!file) throw FileErr(fName,"could not open for writing");
    for(int s=0;s<g.getN();s++){
        GameRec rec=mkRec(g.getPly(s),g.getId(),g.getN());
        file.write(reinterpret_cast<char *>(&rec),sizeof(rec));
        if(file.fail()) throw FileErr(fName,"write failed");
    }
    file.close();
    cout<<g.getN()<<" record(s) saved to "<<fName<<"\n";
}

//Read every whole record; damaged ones are counted and skipped
void RecFile::load(){
    recs.clear();
    nBad=0;
    ifstream file(fName.c_str(),ios::in|ios::binary);
    if(!file) return;                          //No file yet = no history
    file.seekg(0L,ios::end);
    long bytes=static_cast<long>(file.tellg());
    if(bytes<0) throw FileErr(fName,"could not find the file size");
    long nAll=bytes/static_cast<long>(sizeof(GameRec));
    if(bytes%static_cast<long>(sizeof(GameRec))!=0)
        cout<<"Warning: an incomplete record at the end was ignored.\n";
    file.seekg(0L,ios::beg);
    GameRec tmp;
    for(long i=0;i<nAll;i++){
        file.read(reinterpret_cast<char *>(&tmp),sizeof(tmp));
        if(file.fail()) break;
        if(valid(tmp)) recs.push_back(tmp);
        else nBad++;
    }
    file.close();
}

//Reject records that are impossible under the rules
bool RecFile::valid(const GameRec &r) const{
    bool term=false;
    for(int i=0;i<=Player::NAMSZ;i++) if(r.name[i]=='\0') term=true;
    if(!term||r.name[0]=='\0') return false;
    if(r.gameId<1||r.nPlayers<Game::MINPLY||r.nPlayers>Game::MAXPLY) return false;
    if((r.won!=0&&r.won!=1)||(r.cpu!=0&&r.cpu!=1)) return false;
    if(r.rolls<Game::NRNDS||r.rolls>Game::NRNDS*Player::MAXROL) return false;
    if(r.yBonus<0||r.yBonus>12||r.nYahtz<0||r.nYahtz>13) return false;
    for(int c=ScrCard::ACES;c<=ScrCard::SIXES;c++){
        int f=c+1;
        if(r.score[c]<0||r.score[c]>5*f||r.score[c]%f!=0) return false;
    }
    const int sumCat[3]={ScrCard::THRKND,ScrCard::FRKND,ScrCard::CHANCE};
    for(int i=0;i<3;i++){
        int v=r.score[sumCat[i]];
        if(v!=0&&(v<5||v>30)) return false;
    }
    if(r.score[ScrCard::FULLHS]!=0&&r.score[ScrCard::FULLHS]!=ScrCard::FULLPT) return false;
    if(r.score[ScrCard::SMSTRT]!=0&&r.score[ScrCard::SMSTRT]!=ScrCard::SMPT) return false;
    if(r.score[ScrCard::LGSTRT]!=0&&r.score[ScrCard::LGSTRT]!=ScrCard::LGPT) return false;
    if(r.score[ScrCard::YAHTZE]!=0&&r.score[ScrCard::YAHTZE]!=ScrCard::YHTPT) return false;
    int up=upOf(r);
    if(r.upBon!=(up>=ScrCard::UPMIN?ScrCard::UPBON:0)) return false;
    return r.total==up+r.upBon+loOf(r)+ScrCard::YBONPT*r.yBonus;
}

//Largest saved game ID + 1
int RecFile::nextId(){
    try{
        load();
    }
    catch(FileErr &){
        return 1;
    }
    int best=0;
    for(int i=0;i<size();i++)
        if(recs[i].gameId>best) best=recs[i].gameId;
    return best+1;
}

void RecFile::show() const{
    cout<<"\n"<<setw(5)<<"Game"<<"  "<<left<<setw(22)<<"Player"<<right
        <<setw(6)<<"Upper"<<setw(6)<<"Bonus"<<setw(6)<<"Lower"<<setw(7)<<"YahBon"
        <<setw(6)<<"Total"<<setw(6)<<"Rolls"<<"  Result\n";
    for(int i=0;i<size();i++){
        const GameRec &r=recs[i];
        string nm(r.name);
        if(r.cpu) nm+=" (CPU)";
        cout<<setw(5)<<r.gameId<<"  "<<left<<setw(22)<<nm<<right
            <<setw(6)<<upOf(r)<<setw(6)<<r.upBon<<setw(6)<<loOf(r)
            <<setw(7)<<ScrCard::YBONPT*r.yBonus<<setw(6)<<r.total
            <<setw(6)<<r.rolls<<"  "<<(r.won?"Win":"Loss")<<"\n";
    }
    cout<<size()<<" record(s)\n";
}

//Ten best totals ever, using the STL sort on a copy
void RecFile::topTen() const{
    vector<GameRec> tmp=recs;
    sort(tmp.begin(),tmp.end(),byTot);
    cout<<"\n========== TOP 10 SCORES ==========\n";
    for(int i=0;i<10&&i<static_cast<int>(tmp.size());i++){
        string nm(tmp[i].name);
        if(tmp[i].cpu) nm+=" (CPU)";
        cout<<setw(3)<<i+1<<". "<<left<<setw(26)<<nm<<right<<setw(5)<<tmp[i].total
            <<"   (Game #"<<tmp[i].gameId<<")\n";
    }
}

//Statistics for one name (blank = everyone), built with the Stats<T> template
void RecFile::stats(const string &nm) const{
    Stats<int> tot;                            //Grand totals
    Stats<float> rpt;                          //Rolls per turn
    Stats<int> catSt[ScrCard::NCAT];           //Array of template objects
    int catHit[ScrCard::NCAT]={0};
    int hist[NBIN]={0};
    int wins=0,nBon=0,nYGam=0,nYhtz=0,yBon=0,nZero=0;
    for(int i=0;i<size();i++){
        const GameRec &r=recs[i];
        if(!nm.empty()){
            string rn(r.name);
            bool same=rn.length()==nm.length();
            for(size_t k=0;same&&k<rn.length();k++)
                if(toupper(static_cast<unsigned char>(rn[k]))!=
                   toupper(static_cast<unsigned char>(nm[k]))) same=false;
            if(!same) continue;
        }
        tot.add(r.total);
        rpt.add(r.rolls/static_cast<float>(Game::NRNDS));
        if(r.won) wins++;
        if(r.upBon==ScrCard::UPBON) nBon++;
        if(r.nYahtz>=1) nYGam++;
        nYhtz+=r.nYahtz;
        yBon+=r.yBonus;
        for(int c=0;c<ScrCard::NCAT;c++){
            catSt[c].add(r.score[c]);
            if(r.score[c]>0) catHit[c]++;
            else nZero++;
        }
        int bin=r.total/BINWD;
        if(bin>NBIN-1) bin=NBIN-1;
        hist[bin]++;
    }
    int n=tot.size();
    if(n==0){
        cout<<"No records found for "<<nm<<".\n";
        return;
    }
    float fn=static_cast<float>(n);
    cout<<fixed<<setprecision(1);
    cout<<"\n=============== STATISTICS ===============\n"
        <<"Player-games analysed (n): "<<n<<"\n"
        <<"Wins / Losses: "<<wins<<" / "<<n-wins
        <<"    Winning %: "<<wins/fn*100.0f<<"%\n"
        <<"Mean: "<<tot.mean()<<"   Median: "<<tot.median()
        <<"   Min: "<<tot.low()<<"   Max: "<<tot.high()
        <<"   Range: "<<tot.high()-tot.low()<<"\n"
        <<"Average rolls per turn: "<<rpt.mean()<<"\n"
        <<"Upper bonus earned: "<<nBon/fn*100.0f<<"% of games\n"
        <<"Games with at least one Yahtzee: "<<nYGam/fn*100.0f<<"%  ("
        <<nYhtz<<" Yahtzees, "<<yBon<<" bonuses)\n"
        <<"Zero entries: "<<nZero/(ScrCard::NCAT*fn)*100.0f<<"% of boxes\n\n";
    cout<<left<<setw(18)<<"Category"<<right<<setw(9)<<"Average"<<setw(11)<<"Hit rate"<<"\n";
    for(int c=0;c<ScrCard::NCAT;c++)
        cout<<left<<setw(18)<<ScrCard::catNam(c)<<right<<setw(9)<<catSt[c].mean()
            <<setw(10)<<catHit[c]/fn*100.0f<<"%\n";
    cout<<"\nScore distribution (each * = one player-game):\n";
    for(int b=0;b<NBIN;b++){
        string lab=to_string(b*BINWD)+
                   (b==NBIN-1?"+":"-"+to_string(b*BINWD+BINWD-1));
        cout<<"  "<<left<<setw(8)<<lab<<right<<"| "<<string(hist[b],'*')
            <<" ("<<hist[b]<<")\n";
    }
    cout.unsetf(ios::fixed);
    cout<<setprecision(6);
}

void RecFile::expCSV() const{
    ofstream csv(csvNam.c_str());
    if(!csv) throw FileErr(csvNam,"could not open for writing");
    csv<<"gameId,name,nPly,cpu";
    for(int c=0;c<ScrCard::NCAT;c++) csv<<","<<ScrCard::catNam(c);
    csv<<",upBon,yBonus,total,rolls,nYahtz,won\n";
    for(int i=0;i<size();i++){
        const GameRec &r=recs[i];
        csv<<r.gameId<<",\"";
        for(size_t k=0;k<strlen(r.name);k++){
            if(r.name[k]=='"') csv<<"\"\"";    //Double any quote
            else csv<<r.name[k];
        }
        csv<<"\","<<r.nPlayers<<","<<r.cpu;
        for(int c=0;c<ScrCard::NCAT;c++) csv<<","<<r.score[c];
        csv<<","<<r.upBon<<","<<r.yBonus<<","<<r.total<<","
           <<r.rolls<<","<<r.nYahtz<<","<<r.won<<"\n";
    }
    csv.close();
    cout<<size()<<" rows written to "<<csvNam<<"\n";
}