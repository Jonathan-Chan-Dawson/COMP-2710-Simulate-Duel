#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>
using namespace std;
// prototypes
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);
/* Input: A_alive indicates whether Aaron is alive */
/* B_alive indicates whether Bob is alive */
/* C_alive indicates whether Charlie is alive */
/* Return: true if at least two are alive */
/* otherwise return false */
/*
 * Add other function prototypes below
 */
void test_at_least_two_alive(void);
/* This is a test driver for at_least_two_alive() */
/*
 * Add more prototypes for other test drivers below
 */
int main()
{
  /*
   * This is the main function
   * ...
   */
  int shoot_target_result;

  shoot_target_result = rand() % 100;
  if (shoot_target_result <= 25)
  {
    std::cout << "Hit the target\n";
    /* add more code here */
  }
}
/* Implementation of at_least_two_alive() */
bool at_least_two_alive(bool a_alive, bool b_alive, bool c_alive)
{
  /* add the implementation below */
}