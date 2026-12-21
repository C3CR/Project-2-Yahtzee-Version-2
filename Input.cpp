// File: Input.cpp   Purpose: Input checks, same rules as the Project 1 pseudocode
#include <iostream>
#include <cctype>
#include "Input.h"
#include "YhtExcp.h"

//Copy of s without leading and trailing spaces/tabs
string trimStr(const string &s){
    int first=0;
    int len=static_cast<int>(s.length());
    while(first<len&&isspace(static_cast<unsigned char>(s[first]))) first++;
    if(first==len) return "";
    int last=len-1;
    while(isspace(static_cast<unsigned char>(s[last]))) last--;
    return s.substr(first,last-first+1);
}

//Whole number from lo to hi, digits only, at most 3 characters
int getInt(const string &prm,int lo,int hi){
    string line;
    int val=0;
    bool good;
    do{
        cout<<prm;
        if(!getline(cin,line)) throw InputEnd("number prompt");
        line=trimStr(line);
        good=!line.empty()&&line.length()<=3;
        for(size_t i=0;good&&i<line.length();i++)
            if(!isdigit(static_cast<unsigned char>(line[i]))) good=false;
        if(good){
            val=stoi(line);
            if(val<lo||val>hi) good=false;
        }
        if(!good) cout<<"Please enter a whole number from "<<lo<<" to "<<hi<<".\n";
    }while(!good);
    return val;
}

//One letter (any case) from valid, returned in capitals
char getChc(const string &prm,const string &valid){
    string line;
    while(true){
        cout<<prm;
        if(!getline(cin,line)) throw InputEnd("letter prompt");
        line=trimStr(line);
        if(line.length()==1){
            char ch=static_cast<char>(toupper(static_cast<unsigned char>(line[0])));
            if(valid.find(ch)!=string::npos) return ch;
        }
        cout<<"Please type one of: "<<valid<<"\n";
    }
}