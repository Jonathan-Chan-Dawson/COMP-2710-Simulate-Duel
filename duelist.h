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
  string id_;
  int avg_shots_per_hit; // Hits 1 out of X Shots
  bool is_alive_;

public:
  Duelist::Duelist(string, int);
  const std::string &Duelist::get_name() const // By Doing &, returns to the original string instead of a copy
  {
    return name_;
  }
  const std::string &Duelist::get_id() const // By Doing &, returns to the original string instead of a copy
  {
    return id_;
  }
  bool Duelist::get_is_alive()
  {
    return is_alive_;
  }
  void Duelist::set_is_alive(bool alive)
  {
    is_alive_ = alive;
  }

  void simulate_turn(string); // string will be the number id in the array, or the ID
};

#endif