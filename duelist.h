/*
Final Class Has 3 Duelists:
Aaron (1/3), Bob (1/2), and Charlie (1/1)
may not need
*/
#include <iostream>
#include <string>

using namespace std;

#ifndef DUELIST_H
#define DUELIST_H

class Duelist
{
private:
  string name_;
  int avg_shots_per_hit; // Hits 1 out of X Shots

public:
  Duelist::Duelist(string, int);
};

#endif