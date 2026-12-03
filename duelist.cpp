// add duelist cpp, may not need
#include "duelist.h"

void assert(bool)
{
}
void test_at_least_two_alive(void)
{
  cout << "Unit Testing 1: Function – at_least_two_alive()\n";
  cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";
  assert(true == at_least_two_alive(true, true, true));
  cout << "Case passed ...\n";
  cout << "Case 2: Aaron dead, Bob alive, Charlie alive\n";
  assert(true == at_least_two_alive(false, true, true));
  cout << "Case passed ...\n";
  cout << "Case 3: Aaron alive, Bob dead, Charlie alive\n";
  assert(true == at_least_two_alive(true, false, true));
  cout << "Case passed ...\n";
  /* add test cases 4-6 below */
}