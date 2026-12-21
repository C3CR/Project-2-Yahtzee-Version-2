// File: Input.h   Purpose: Careful keyboard input from Project 1
#ifndef INPUT_H
#define INPUT_H

#include <string>
using namespace std;

string trimStr(const string &);
int getInt(const string &,int,int);          //Throws InputEnd
char getChc(const string &,const string &);  //Throws InputEnd

#endif /* INPUT_H */