
#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>
#include <iomanip>

using namespace std;

// GLOBAL CONSTANTS
const int NUM_DUELS = 10000;
const double AARON_ACCURACY = 1.0 / 3.0;
const double BOB_ACCURACY = 1.0 / 2.0;
const double CHARLIE_ACCURACY = 1.0;

// Function prototypes
bool at_least_two_alive(bool a_alive, bool b_alive, bool c_alive);

void Aaron_shoots1(bool& b_alive, bool& c_alive);
void Bob_shoots(bool& a_alive, bool& c_alive);
void Charlie_shoots(bool& a_alive, bool& b_alive);
void Aaron_shoots2(bool& b_alive, bool& c_alive);

int simulate_duel(int strategy);

// Test driver prototypes
void test_at_least_two_alive(void);
void test_Aaron_shoots1(void);
void test_Bob_shoots(void);
void test_Charlie_shoots(void);
void test_Aaron_shoots2(void);

// Controls shooting output during unit testing
bool testing = false;

// Main function
int main() {

    srand(time(0));

    cout << "*** Welcome to the Duel Simulator ***\n\n";

    // Run all five unit tests
    testing = true;

    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    testing = false;

    // Store wins for both strategies
    int Aaron_wins1 = 0;
    int Bob_wins1 = 0;
    int Charlie_wins1 = 0;

    int Aaron_wins2 = 0;
    int Bob_wins2 = 0;
    int Charlie_wins2 = 0;

    // Run strategy 1
    cout << "\nReady to test strategy 1 (run 10000 times):\n";

    for (int i = 0; i < NUM_DUELS; i++) {

        int winner = simulate_duel(1);

        if (winner == 1) {
            Aaron_wins1++;
        }
        else if (winner == 2) {
            Bob_wins1++;
        }
        else if (winner == 3) {
            Charlie_wins1++;
        }
    }

    assert(Aaron_wins1 + Bob_wins1 + Charlie_wins1 == NUM_DUELS);

    cout << fixed << setprecision(2);

    cout << "Aaron won " << Aaron_wins1 << "/" << NUM_DUELS
         << " duels or " << Aaron_wins1 * 100.0 / NUM_DUELS
         << "%\n";

    cout << "Bob won " << Bob_wins1 << "/" << NUM_DUELS
         << " duels or " << Bob_wins1 * 100.0 / NUM_DUELS
         << "%\n";

    cout << "Charlie won " << Charlie_wins1 << "/" << NUM_DUELS
         << " duels or " << Charlie_wins1 * 100.0 / NUM_DUELS
         << "%\n";

    // Run strategy 2
    cout << "\nReady to test strategy 2 (run 10000 times):\n";

    for (int i = 0; i < NUM_DUELS; i++) {

        int winner = simulate_duel(2);

        if (winner == 1) {
            Aaron_wins2++;
        }
        else if (winner == 2) {
            Bob_wins2++;
        }
        else if (winner == 3) {
            Charlie_wins2++;
        }
    }

    assert(Aaron_wins2 + Bob_wins2 + Charlie_wins2 == NUM_DUELS);

    cout << "Aaron won " << Aaron_wins2 << "/" << NUM_DUELS
         << " duels or " << Aaron_wins2 * 100.0 / NUM_DUELS
         << "%\n";

    cout << "Bob won " << Bob_wins2 << "/" << NUM_DUELS
         << " duels or " << Bob_wins2 * 100.0 / NUM_DUELS
         << "%\n";

    cout << "Charlie won " << Charlie_wins2 << "/" << NUM_DUELS
         << " duels or " << Charlie_wins2 * 100.0 / NUM_DUELS
         << "%\n";

    // Compare strategies
    if (Aaron_wins2 > Aaron_wins1) {
        cout << "\nStrategy 2 is better than strategy 1.\n";
    }
    else if (Aaron_wins1 > Aaron_wins2) {
        cout << "\nStrategy 1 is better than strategy 2.\n";
    }
    else {
        cout << "\nBoth strategies are equally effective.\n";
    }

    return 0;
}

// Check if at least two duelists are alive
bool at_least_two_alive(bool a_alive, bool b_alive, bool c_alive) {

    return (a_alive && b_alive) ||
           (a_alive && c_alive) ||
           (b_alive && c_alive);
}

// Strategy 1: Aaron shoots the most accurate opponent
void Aaron_shoots1(bool& b_alive, bool& c_alive) {

    // Precondition
    assert(b_alive || c_alive);

    double shot = rand() / (RAND_MAX + 1.0);

    if (c_alive) {

        if (testing)
            cout << "    Aaron is shooting at Charlie\n";

        if (shot < AARON_ACCURACY) {
            c_alive = false;

            if (testing)
                cout << "    Charlie is dead.\n";
        }
        else if (testing) {
            cout << "    Aaron misses.\n";
        }
    }
    else if (b_alive) {

        if (testing)
            cout << "    Aaron is shooting at Bob\n";

        if (shot < AARON_ACCURACY) {
            b_alive = false;

            if (testing)
                cout << "    Bob is dead.\n";
        }
        else if (testing) {
            cout << "    Aaron misses.\n";
        }
    }
}

// Bob shoots the most accurate opponent
void Bob_shoots(bool& a_alive, bool& c_alive) {

    // Precondition
    assert(a_alive || c_alive);

    double shot = rand() / (RAND_MAX + 1.0);

    if (c_alive) {

        if (testing)
            cout << "    Bob is shooting at Charlie\n";

        if (shot < BOB_ACCURACY) {
            c_alive = false;

            if (testing)
                cout << "    Charlie is dead.\n";
        }
        else if (testing) {
            cout << "    Bob misses.\n";
        }
    }
    else if (a_alive) {

        if (testing)
            cout << "    Bob is shooting at Aaron\n";

        if (shot < BOB_ACCURACY) {
            a_alive = false;

            if (testing)
                cout << "    Aaron is dead.\n";
        }
        else if (testing) {
            cout << "    Bob misses.\n";
        }
    }
}

// Charlie always hits his target
void Charlie_shoots(bool& a_alive, bool& b_alive) {

    // Precondition
    assert(a_alive || b_alive);

    double shot = rand() / (RAND_MAX + 1.0);

    if (b_alive) {

        if (testing)
            cout << "    Charlie is shooting at Bob\n";

        if (shot < CHARLIE_ACCURACY) {
            b_alive = false;

            if (testing)
                cout << "    Bob is dead.\n";
        }
    }
    else if (a_alive) {

        if (testing)
            cout << "    Charlie is shooting at Aaron\n";

        if (shot < CHARLIE_ACCURACY) {
            a_alive = false;

            if (testing)
                cout << "    Aaron is dead.\n";
        }
    }
}

// Strategy 2: Aaron intentionally misses when both opponents are alive
void Aaron_shoots2(bool& b_alive, bool& c_alive) {

    // Precondition
    assert(b_alive || c_alive);

    if (b_alive && c_alive) {

        if (testing) {
            cout << "    Aaron intentionally misses his first shot\n";
            cout << "    Both Bob and Charlie are alive.\n";
        }
    }
    else {
        Aaron_shoots1(b_alive, c_alive);
    }
}

// Simulate one duel
int simulate_duel(int strategy) {

    assert(strategy == 1 || strategy == 2);

    bool a_alive = true;
    bool b_alive = true;
    bool c_alive = true;

    while (at_least_two_alive(a_alive, b_alive, c_alive)) {

        if (a_alive && at_least_two_alive(a_alive, b_alive, c_alive)) {

            if (strategy == 1) {
                Aaron_shoots1(b_alive, c_alive);
            }
            else {
                Aaron_shoots2(b_alive, c_alive);
            }
        }

        if (b_alive && at_least_two_alive(a_alive, b_alive, c_alive)) {
            Bob_shoots(a_alive, c_alive);
        }

        if (c_alive && at_least_two_alive(a_alive, b_alive, c_alive)) {
            Charlie_shoots(a_alive, b_alive);
        }
    }

    // Exactly one duelist must remain alive
    assert(a_alive + b_alive + c_alive == 1);

    if (a_alive) {
        return 1;
    }
    else if (b_alive) {
        return 2;
    }
    else {
        return 3;
    }
}

// Unit Testing 1
void test_at_least_two_alive(void) {

    cout << "Unit Testing 1: Function - at_least_two_alive()\n";

    cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(at_least_two_alive(true, true, true) == true);
    cout << "Case passed ...\n";

    cout << "Case 2: Aaron dead, Bob alive, Charlie alive\n";
    assert(at_least_two_alive(false, true, true) == true);
    cout << "Case passed ...\n";

    cout << "Case 3: Aaron alive, Bob dead, Charlie alive\n";
    assert(at_least_two_alive(true, false, true) == true);
    cout << "Case passed ...\n";

    cout << "Case 4: Aaron alive, Bob alive, Charlie dead\n";
    assert(at_least_two_alive(true, true, false) == true);
    cout << "Case passed ...\n";

    cout << "Case 5: Aaron dead, Bob dead, Charlie alive\n";
    assert(at_least_two_alive(false, false, true) == false);
    cout << "Case passed ...\n";

    cout << "Case 6: Aaron dead, Bob alive, Charlie dead\n";
    assert(at_least_two_alive(false, true, false) == false);
    cout << "Case passed ...\n";

    cout << "Case 7: Aaron alive, Bob dead, Charlie dead\n";
    assert(at_least_two_alive(true, false, false) == false);
    cout << "Case passed ...\n";

    cout << "Case 8: Aaron dead, Bob dead, Charlie dead\n";
    assert(at_least_two_alive(false, false, false) == false);
    cout << "Case passed ...\n\n";
}

// Unit Testing 2
void test_Aaron_shoots1(void) {

    bool b_alive;
    bool c_alive;

    cout << "Unit Testing 2: Function Aaron_shoots1(Bob_alive, Charlie_alive)\n";

    cout << "Case 1: Bob alive, Charlie alive\n";
    b_alive = true;
    c_alive = true;

    Aaron_shoots1(b_alive, c_alive);

    assert(b_alive == true);
    cout << "Case passed ...\n";

    cout << "Case 2: Bob dead, Charlie alive\n";
    b_alive = false;
    c_alive = true;

    Aaron_shoots1(b_alive, c_alive);

    assert(b_alive == false);
    cout << "Case passed ...\n";

    cout << "Case 3: Bob alive, Charlie dead\n";
    b_alive = true;
    c_alive = false;

    Aaron_shoots1(b_alive, c_alive);

    assert(c_alive == false);
    cout << "Case passed ...\n\n";
}

// Unit Testing 3
void test_Bob_shoots(void) {

    bool a_alive;
    bool c_alive;

    cout << "Unit Testing 3: Function Bob_shoots(Aaron_alive, Charlie_alive)\n";

    cout << "Case 1: Aaron alive, Charlie alive\n";
    a_alive = true;
    c_alive = true;

    Bob_shoots(a_alive, c_alive);

    assert(a_alive == true);
    cout << "Case passed ...\n";

    cout << "Case 2: Aaron dead, Charlie alive\n";
    a_alive = false;
    c_alive = true;

    Bob_shoots(a_alive, c_alive);

    assert(a_alive == false);
    cout << "Case passed ...\n";

    cout << "Case 3: Aaron alive, Charlie dead\n";
    a_alive = true;
    c_alive = false;

    Bob_shoots(a_alive, c_alive);

    assert(c_alive == false);
    cout << "Case passed ...\n\n";
}

// Unit Testing 4
void test_Charlie_shoots(void) {

    bool a_alive;
    bool b_alive;

    cout << "Unit Testing 4: Function Charlie_shoots(Aaron_alive, Bob_alive)\n";

    cout << "Case 1: Aaron alive, Bob alive\n";
    a_alive = true;
    b_alive = true;

    Charlie_shoots(a_alive, b_alive);

    assert(a_alive == true && b_alive == false);
    cout << "Case passed ...\n";

    cout << "Case 2: Aaron dead, Bob alive\n";
    a_alive = false;
    b_alive = true;

    Charlie_shoots(a_alive, b_alive);

    assert(a_alive == false && b_alive == false);
    cout << "Case passed ...\n";

    cout << "Case 3: Aaron alive, Bob dead\n";
    a_alive = true;
    b_alive = false;

    Charlie_shoots(a_alive, b_alive);

    assert(a_alive == false && b_alive == false);
    cout << "Case passed ...\n\n";
}

// Unit Testing 5
void test_Aaron_shoots2(void) {

    bool b_alive;
    bool c_alive;

    cout << "Unit Testing 5: Function Aaron_shoots2(Bob_alive, Charlie_alive)\n";

    cout << "Case 1: Bob alive, Charlie alive\n";
    b_alive = true;
    c_alive = true;

    Aaron_shoots2(b_alive, c_alive);

    assert(b_alive == true && c_alive == true);
    cout << "Case passed ...\n";

    cout << "Case 2: Bob dead, Charlie alive\n";
    b_alive = false;
    c_alive = true;

    Aaron_shoots2(b_alive, c_alive);

    assert(b_alive == false);
    cout << "Case passed ...\n";

    cout << "Case 3: Bob alive, Charlie dead\n";
    b_alive = true;
    c_alive = false;

    Aaron_shoots2(b_alive, c_alive);

    assert(c_alive == false);
    cout << "Case passed ...\n\n";
}
