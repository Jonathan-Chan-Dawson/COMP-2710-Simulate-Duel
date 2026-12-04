#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>
using namespace std;

const int    TOTAL_RUNS    = 10000;     // number of duels per strategy
const double AARON_PROB    = 1.0 / 3.0; // aaron's hit probability
const double BOB_PROB      = 1.0 / 2.0; // bob's hit probability
const double CHARLIE_PROB  = 1.0;       // charlie never misses
static bool verbose = true;          // print shot-by-shot output

bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive); // return true if at least two are alive, if not then false

void Aaron_shoots1(bool& B_alive, bool& C_alive);   // strategy 1
void Bob_shoots(bool& A_alive, bool& C_alive);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void Aaron_shoots2(bool& B_alive, bool& C_alive);   // strategy 2

void test_at_least_two_alive(void);
void test_Aaron_shoots1(void);
void test_Bob_shoots(void);
void test_Charlie_shoots(void);
void test_Aaron_shoots2(void);

bool shoot(double prob);                            // true on a hit
void run_strategy(int strategy, int& a_wins, int& b_wins, int& c_wins);
void print_line(const char* name, int wins);
void print_results(int a_wins, int b_wins, int c_wins);

int main()
{
    srand(time(0));
    cout << "*** Welcome to Xiao Qin's Duel Simulator ***\n";

    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    int a1 = 0, b1 = 0, c1 = 0;
    cout << "Ready to test strategy 1 (run " << TOTAL_RUNS << " times):\n";
    run_strategy(1, a1, b1, c1);
    print_results(a1, b1, c1);

    int a2 = 0, b2 = 0, c2 = 0;
    cout << "Ready to test strategy 2 (run " << TOTAL_RUNS << " times):\n";
    run_strategy(2, a2, b2, c2);
    print_results(a2, b2, c2);

    if (a2 > a1)
        cout << "Strategy 2 is better than strategy 1.\n";
    else
        cout << "Strategy 1 is better than strategy 2.\n";

    return 0;
}

bool shoot(double prob) {
    return (rand() / (RAND_MAX + 1.0)) < prob;
}

void run_strategy(int strategy, int& a_wins, int& b_wins, int& c_wins) {
    verbose = false;
    for (int i = 0; i < TOTAL_RUNS; i++) {
        bool A = true, B = true, C = true;
        while (at_least_two_alive(A, B, C)) {
            if (A) {
                if (strategy == 1) Aaron_shoots1(B, C);
                else               Aaron_shoots2(B, C);
            }
            if (!at_least_two_alive(A, B, C)) break;
            if (B) Bob_shoots(A, C);
            if (!at_least_two_alive(A, B, C)) break;
            if (C) Charlie_shoots(A, B);
        }
        if (A)      a_wins++;
        else if (B) b_wins++;
        else        c_wins++;
    }
    verbose = true;
}

void print_line(const char* name, int wins) {
    int hundredths = (int)((long long)wins * 10000 / TOTAL_RUNS);
    int whole = hundredths / 100;
    int frac  = hundredths % 100;
    cout << name << " won " << wins << "/" << TOTAL_RUNS << " duels or "
         << whole << "." << (frac < 10 ? "0" : "") << frac << "%\n";
}

void print_results(int a_wins, int b_wins, int c_wins) {
    print_line("Aaron", a_wins);
    print_line("Bob", b_wins);
    print_line("Charlie", c_wins);
}

//required function
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive) {
    int count = (A_alive ? 1 : 0) + (B_alive ? 1 : 0) + (C_alive ? 1 : 0);
    return count >= 2;
}

void Aaron_shoots1(bool& B_alive, bool& C_alive) {
    // shoot the most accurate shooter still alive
    if (C_alive) {
        if (verbose) cout << "\tAaron is shooting at Charlie\n";
        if (shoot(AARON_PROB)) { C_alive = false; if (verbose) cout << "\tCharlie is dead.\n"; }
        else if (verbose) cout << "\tAaron misses.\n";
    } else if (B_alive) {
        if (verbose) cout << "\tAaron is shooting at Bob\n";
        if (shoot(AARON_PROB)) { B_alive = false; if (verbose) cout << "\tBob is dead.\n"; }
        else if (verbose) cout << "\tAaron misses.\n";
    }
}

void Bob_shoots(bool& A_alive, bool& C_alive) {
    if (C_alive) {
        if (verbose) cout << "\tBob is shooting at Charlie\n";
        if (shoot(BOB_PROB)) { C_alive = false; if (verbose) cout << "\tCharlie is dead.\n"; }
        else if (verbose) cout << "\tBob misses.\n";
    } else if (A_alive) {
        if (verbose) cout << "\tBob is shooting at Aaron\n";
        if (shoot(BOB_PROB)) { A_alive = false; if (verbose) cout << "\tAaron is dead.\n"; }
        else if (verbose) cout << "\tBob misses.\n";
    }
}

void Charlie_shoots(bool& A_alive, bool& B_alive) {
    if (B_alive) {
        if (verbose) cout << "\tCharlie is shooting at Bob\n";
        if (shoot(CHARLIE_PROB)) { B_alive = false; if (verbose) cout << "\tBob is dead.\n"; }
        else if (verbose) cout << "\tCharlie misses.\n";
    } else if (A_alive) {
        if (verbose) cout << "\tCharlie is shooting at Aaron\n";
        if (shoot(CHARLIE_PROB)) { A_alive = false; if (verbose) cout << "\tAaron is dead.\n"; }
        else if (verbose) cout << "\tCharlie misses.\n";
    }
}

void Aaron_shoots2(bool& B_alive, bool& C_alive) {
    // strategy 2: if both bob and charlie are alive, aaron intentionally misses
    if (B_alive && C_alive) {
        if (verbose) cout << "\tAaron intentionally misses his first shot\n";
        if (verbose) cout << "\tBoth Bob and Charlie are alive.\n";
    } else {
        Aaron_shoots1(B_alive, C_alive);
    }
}

//unit test drivers
void test_at_least_two_alive(void) {
    cout << "\nUnit Testing 1: Function - at_least_two_alive()\n";

    cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(true, true, true));
    cout << "Case passed ...\n";
    cout << "Case 2: Aaron dead, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(false, true, true));
    cout << "Case passed ...\n";
    cout << "Case 3: Aaron alive, Bob dead, Charlie alive\n";
    assert(true == at_least_two_alive(true, false, true));
    cout << "Case passed ...\n";
    cout << "Case 4: Aaron alive, Bob alive, Charlie dead\n";
    assert(true == at_least_two_alive(true, true, false));
    cout << "Case passed ...\n";
    cout << "Case 5: Aaron dead, Bob dead, Charlie alive\n";
    assert(false == at_least_two_alive(false, false, true));
    cout << "Case passed ...\n";
    cout << "Case 6: Aaron dead, Bob alive, Charlie dead\n";
    assert(false == at_least_two_alive(false, true, false));
    cout << "Case passed ...\n";
    cout << "Case 7: Aaron alive, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(true, false, false));
    cout << "Case passed ...\n";
    cout << "Case 8: Aaron dead, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(false, false, false));
    cout << "Case passed ...\n";
}

void test_Aaron_shoots1(void) {
    cout << "\nUnit Testing 2: Function Aaron_shoots1(Bob_alive, Charlie_alive)\n";
    bool B, C;

    cout << "Case 1: Bob alive, Charlie alive\n";
    B = true; C = true;
    Aaron_shoots1(B, C);
    assert(B == true);          //aaron targets charlie, so bob must survive
    cout << "Case passed ...\n";

    cout << "Case 2: Bob dead, Charlie alive\n";
    B = false; C = true;
    Aaron_shoots1(B, C);
    assert(B == false);         // a dead man stays dead
    cout << "Case passed ...\n";

    cout << "Case 3: Bob alive, Charlie dead\n";
    B = true; C = false;
    Aaron_shoots1(B, C);
    assert(C == false);
    cout << "Case passed ...\n";
}

void test_Bob_shoots(void) {
    cout << "\nUnit Testing 3: Function Bob_shoots(Aaron_alive, Charlie_alive)\n";
    bool A, C;

    cout << "Case 1: Aaron alive, Charlie alive\n";
    A = true; C = true;
    Bob_shoots(A, C);
    assert(A == true);          // bob targets charlie
    cout << "Case passed ...\n";

    cout << "Case 2: Aaron dead, Charlie alive\n";
    A = false; C = true;
    Bob_shoots(A, C);
    assert(A == false);
    cout << "Case passed ...\n";

    cout << "Case 3: Aaron alive, Charlie dead\n";
    A = true; C = false;
    Bob_shoots(A, C);
    assert(C == false);
    cout << "Case passed ...\n";
}

void test_Charlie_shoots(void) {
    cout << "\nUnit Testing 4: Function Charlie_shoots(Aaron_alive, Bob_alive)\n";
    bool A, B;

    cout << "Case 1: Aaron alive, Bob alive\n";
    A = true; B = true;
    Charlie_shoots(A, B);
    assert(B == false && A == true);    // charlie never misses
    cout << "Case passed ...\n";

    cout << "Case 2: Aaron dead, Bob alive\n";
    A = false; B = true;
    Charlie_shoots(A, B);
    assert(B == false && A == false);
    cout << "Case passed ...\n";

    cout << "Case 3: Aaron alive, Bob dead\n";
    A = true; B = false;
    Charlie_shoots(A, B);
    assert(A == false && B == false);
    cout << "Case passed ...\n";
}

void test_Aaron_shoots2(void) {
    cout << "\nUnit Testing 5: Function Aaron_shoots2(Bob_alive, Charlie_alive)\n";
    bool B, C;

    cout << "Case 1: Bob alive, Charlie alive\n";
    B = true; C = true;
    Aaron_shoots2(B, C);
    assert(B == true && C == true);     // intentional miss
    cout << "Case passed ...\n";

    cout << "Case 2: Bob dead, Charlie alive\n";
    B = false; C = true;
    Aaron_shoots2(B, C);
    assert(B == false);
    cout << "Case passed ...\n";

    cout << "Case 3: Bob alive, Charlie dead\n";
    B = true; C = false;
    Aaron_shoots2(B, C);
    assert(C == false);
    cout << "Case passed ...\n";
}
