// this is where the 'fight each other' gets in que. and happens.

/*
Final Class Has 3 Duelists:
Aaron (1/3), Bob (1/2), and Charlie (1/1)
And Jonathan has Severely Overcomplicated the Code in a Very Brilliant Effort
*/
#include <iostream>
#include <string>
#include <vector>
#include "duelist.h"

using namespace std;

#ifndef TRUEL_H
#define TRUEL_H

// Truel Will have Duelist, at Duelist
class Truel
{
private:
  std::vector<Duelist> duelist;
  int avg_shots_per_hit; // Hits 1 out of X Shots

public:
  Truel::Truel(string, int);
  /*
  void progress();
  int shoot_target_result;

  shoot_target_result = rand() % 100;
  if (shoot_target_result <= 25)
  {
    std::cout << "Hit the target\n";
    // add more code here
  }
  */
};

#endif