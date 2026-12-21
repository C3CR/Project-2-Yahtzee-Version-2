# Project-2-Yahtzee-Version-2
(Object-Oriented C++)

Author: Cesar Cervantes
Course: CSC/CIS 17A: Programming Concepts and Methodology II: C++
Date: December 2026

A console version of Hasbro's Yahtzee for 2–4 players, each a Human or a Computer. This is my Project 1 Yahtzee, rebuilt with classes using Gaddis Chapters 13–16: classes, inheritance, polymorphism, exceptions, templates and the STL.

Features
2–4 players. Each seat can be a Human or a Computer (CPU) player
Full 13-round game with up to 3 rolls per turn and holding/releasing dice
All official scoring rules, including the 35-point upper bonus and the extra-Yahtzee (joker) rules
Roll-off to decide who goes first
Every finished game is saved to a binary file (Yahtzee2.dat)
View Records, Top 10 Scores and Statistics (mean, median, min/max, win %, category hit rates, score histogram)
Export all records to CSV (Yahtzee2.csv) for Excel or Python
Careful input checking. Ending input (Ctrl+D / Ctrl+Z) exits cleanly with no memory leaks
Hidden self-test (menu choice 9) that runs 24 scoring and class checks
Building and running
Terminal (macOS / Linux)
bash
cd Project_2
g++ -std=c++11 -Wall *.cpp -o main
./main
VS Code

The default "build active file" task compiles only one file, so linking fails. Use this .vscode/tasks.json instead, then press Cmd+Shift+B:

json
{
  "version": "2.0.0",
  "tasks": [
    {
      "label": "C/C++: g++ build active file",
      "type": "shell",
      "command": "g++ -std=c++11 -g -Wall *.cpp -o main",
      "options": { "cwd": "${fileDirname}" },
      "group": { "kind": "build", "isDefault": true },
      "problemMatcher": ["$gcc"]
    }
  ]
}

Only one .cpp file in the folder may contain int main().

How to play
Choose 1. Play Game and enter the number of players (2–4).
Enter each player's name, then H (Human) or C (Computer).
On your turn the dice are rolled and the program shows what each open box would score.
S scores now. R rerolls.
To hold or release dice, type their positions, for example 1 3 5.
After your last roll, pick a box (1–13). If the box scores 0, you're asked to confirm.
After 13 rounds the highest grand total wins. The results are saved automatically.
Main menu
Choice	Action
1	Play Game
2	View Records
3	Top 10 Scores
4	Statistics (one player, or blank for everyone) plus optional CSV export
5	Exit
9	Hidden scoring self-test
Scoring summary
Box	Requirement	Points
Aces–Sixes	Any	Sum of that face
Upper bonus	Upper total ≥ 63	+35
Three / Four of a Kind	3 / 4 of one face	Sum of all dice
Full House	3 of one face + 2 of another	25
Small / Large Straight	4 / 5 in a row	30 / 40
Yahtzee	5 of one face	50
Chance	Any	Sum of all dice
Yahtzee bonus	Extra Yahtzee after scoring 50	+100 each
Project structure
File(s)	Purpose
main.cpp	Main menu, game set-up, name input, self-test
Die.h / .cpp	One six-sided die
Dice.h / .cpp	Cup of 5 dice (dynamic array of Die)
ScrCard.h / .cpp	13-box score card and the scoring rules
AbsPlyr.h	Abstract player interface
Player.h / .cpp	Data shared by all players
Human.h / .cpp	Keyboard player
Cpu.h / .cpp	Computer player
Game.h / .cpp	One 13-round game
RecFile.h / .cpp	Binary records, Top 10, statistics, CSV export
Stats.h	Stats<T> class template and selSort<T>
Input.h / .cpp	Input validation (getInt, getChc, trimStr)
YhtExcp.h	Exception classes: InputEnd, BadCat, FileErr
docs/	Doxygen configuration, HTML documentation and the PDF reference manual
Class design
AbsPlyr (abstract)
   └── Player ──has-a──► ScrCard
         ├── Human
         └── Cpu

Game ──has-a──► Dice ──has-a──► Die[5]
  └──has──► Player* [2-4]  (polymorphic)

RecFile ──uses──► Stats<int>, Stats<float>, vector<GameRec>
Concepts demonstrated (Chapters 13–16)
Chapter	Concepts	Example
13	Classes, private data, .h/.cpp split, inline, overloaded constructors, destructors, arrays of objects	Die, Dice::Dice(), Game::~Game(), new Die[5]
14	Static members, friend, copy constructor, operator overloading, aggregation	Player::nPlyrs, operator<<, Dice(const Dice&), [] = > ==
15	Protected members, inheritance, polymorphism, abstract class	AbsPlyr → Player → Human / Cpu, plyrs[seat]->takeTrn()
16	Exceptions, templates, STL	InputEnd, Stats<T>, vector, sort, min_element

The full check-off sheet, with file and line numbers, is on the main page of the Doxygen documentation.

Documentation

Open docs/html/index.html in a browser, or open docs/Project2 Yahtzee Doxygen.pdf. Both include:

UML class and collaboration diagrams
Procedural flowcharts (main, playOne, Game::play, Human::takeTrn, Cpu::takeTrn, ScrCard::legal, RecFile::load)
Call graphs and include graphs

To regenerate the documentation:

bash
brew install doxygen graphviz     # once
cd docs
doxygen Doxyfile
Testing

Choose 9 at the main menu. Expected output ends with:

24 of 24 checks passed.

The checks cover every scoring category, the 62/63 upper-bonus boundary, the extra-Yahtzee rules, the BadCat exception, the deep copy in the Dice copy constructor, and the == and > operators.

Files the program creates
File	Contents
Yahtzee2.dat	Binary records, one per player per game (120 bytes each)
Yahtzee2.csv	Created only when you choose CSV export

Yahtzee2.dat is not compatible with Project 1's Yahtzee.dat. The record layout gained a cpu field.

Version history
Version	Changes
V1	Die, Dice and ScrCard classes, exceptions, and a scoring test driver
V2	Player hierarchy (AbsPlyr → Player → Human) and Game: full human-only games
V3 (final)	Cpu player, binary records, Top 10, statistics with Stats<T>, CSV export, self-test, Doxygen docs



[![Architecture diagram of c3cr/project-2-yahtzee-version-2](https://gitdiagram.com/c3cr/project-2-yahtzee-version-2/diagram.png)](https://gitdiagram.com/c3cr/project-2-yahtzee-version-2?utm_source=readme&utm_medium=picture)
