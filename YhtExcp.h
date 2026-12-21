// File: YhtExcp.h   
#ifndef YHTEXCP_H
#define YHTEXCP_H

#include <string>
using namespace std;

//Thrown when the keyboard input ends (Ctrl+D / Ctrl+Z)
//Replaces the -1 and '\0' "flag" returns from Project 1
class InputEnd{
    private:
        string where;
    public:
        InputEnd(string w){where=w;}
        string getWhr() const{return where;}
};

//Thrown when a score box is already filled or out of range
class BadCat{
    private:
        int cat;
        string why;
    public:
        BadCat(int c,string w){cat=c;why=w;}
        int getCat() const{return cat;}
        string getWhy() const{return why;}
};

//Thrown when the record file cannot be opened or written
class FileErr{
    private:
        string fName;
        string why;
    public:
        FileErr(string f,string w){fName=f;why=w;}
        string getFil() const{return fName;}
        string getWhy() const{return why;}
};

#endif /* YHTEXCP_H */