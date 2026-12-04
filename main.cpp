# include <iostream> 
# include <stdlib.h> 
# include <assert.h> 
# include <ctime> 

using namespace std; 

//GLOBAL CONSTANTS
const int NUM_DUELS = 10000; //number of simulated duels
const double AARON_ACCURACY = 1.0/3.0; //Aaron's accuracy (1 out of 3)
const double BOB_ACCURACY = 1.0/2.0; //Bob's accuracy (1 out of 2)
const double CHARLIE_ACCURACY = 1.0; //Charlie's accuracy (1 out of 1)



//prototypes 
bool at_least_two_alive(bool a_alive, bool b_alive, bool c_alive); 
/* Input: a_alive indicates whether Aaron is alive */
/*        b_alive indicates whether Bob is alive */ 
/*        c_alive indicates whether Charlie is alive */ 
/* Return: true if at least two are alive */  
/*         otherwise return false */  

/*   
 * Add other function prototypes below   
 */  
void Aaron_shoots1(bool& b_alive, bool& c_alive);
void Bob_shoots(bool& a_alive, bool& c_alive);
void Charlie_shoots(bool& a_alive, bool& b_alive);
void Aaron_shoots2(bool& b_alive, bool& c_alive);
int simulate_duel(int strategy);
void test_at_least_two_alive(void); 
/* This is a test driver for at_least_two_alive() */  
/*   
 * Add more prototypes for other test drivers below   
 */  
int main()  {  
    /*    
     * This is the main function    
     * ...   */  

    //create the place to store the number of wins for each duelist
    int Aaron_wins1 = 0;
    int Aaron_wins2 = 0;
    int Bob_wins = 0;
    int Charlie_wins = 0;

    //run the simulation 10,000 times for strategy 1
    for (int i = 0; i < NUM_DUELS; i++) {
        simulate_duel(1);
        if (winner == 1) {
            Aaron_wins1++;
        }
        else if (winner == 2) {
            Bob_wins++;
        }
        else if (winner == 3) {
            Charlie_wins++;
        }
    }

    //run the simulation 10,000 times for strategy 2
    //put off the implementation of strategy 2 for Aaron until bob and charlie results are recorded and printed
    for (int i = 0; i < NUM_DUELS; i++) {
        simulate_duel(2);
        if (winner == 1) {
            Aaron_wins2++;
        }
        else if (winner == 2) {
            Bob_wins++;
        }
        else if (winner == 3) {
            Charlie_wins++;
        }
    }

} 

/* Implementation of at_least_two_alive() */ 
bool at_least_two_alive(bool a_alive, bool b_alive, bool c_alive) {        
    /* add the implementation below */
        if (a_alive && b_alive || a_alive && c_alive ||b_alive && c_alive) {
        return true;
    }
    else {
        return false;
    }  
}

int shoot_target_result;
//Strategy 1: Aaron shoots the most accurate shooter
void Aaron_shoots1(bool& b_alive, bool& c_alive) {
    //Kill Charlie if he is alive, otherwise kill Bob
    if (c_alive == true) {
    shoot_target_result = rand() % 3;
        if (shoot_target_result == 0) {
            c_alive = false;
        }   
    }
    else if (b_alive == true) {
        shoot_target_result = rand() % 3;
        if (shoot_target_result == 0) {
            b_alive = false;
        }
    }
}

void Bob_shoots(bool& a_alive, bool& c_alive) {
    //Kill Charlie if he is alive, otherwise kill Aaron
    if (c_alive == true) {
        shoot_target_result = rand() % 2;
        if (shoot_target_result == 0) {
            c_alive = false;
        }
    }
    else if (a_alive == true) {
        shoot_target_result = rand() % 2;
        if (shoot_target_result == 0) {
            a_alive = false;
        }
    }
}

void Charlie_shoots(bool& a_alive, bool& b_alive) {
    //Charlie will always hit his target if he shoots, so kill Bob if alive, otherwise kill Aaron
    if (b_alive == true) {
        b_alive = false;
    }
    else if (a_alive == true) {
        a_alive = false;
    }
}

//Strategy 2: Aaron will intentionally miss if Bob and Charie are alive
void Aaron_shoots2(bool& b_alive, bool& c_alive) {
    //Miss if Charlie and Bob are alive, otherwise kill Charlie if he is alive, otherwise kill Bob
    if (c_alive == true && b_alive == true) {
        //miss
    }
    else if (c_alive == true) {
        shoot_target_result = rand() % 3;
        if (shoot_target_result == 0) {
            c_alive = false;
        }
    }
    else if (b_alive == true) {
        shoot_target_result = rand() % 3;
        if (shoot_target_result == 0) {
            b_alive = false;
        }
    }
}

int simulate_duel(int strategy) {
    bool a_alive = true;
    bool b_alive = true;
    bool c_alive = true;

    int winner = 0; //1 for Aaron, 2 for Bob, 3 for Charlie
//we use at_least_two_alive to avoid logic error of dead person shooting
    while (at_least_two_alive(a_alive, b_alive, c_alive)) {
        if (a_alive) {
            //select strategy 1 or 2 for Aaron
            if (b_alive || c_alive) {
                if (strategy == 1) {
                    Aaron_shoots1(b_alive, c_alive);
                }
                else { 
                    Aaron_shoots2(b_alive, c_alive);
            }
            else { winner = 1; }
        }
        if (b_alive) {
            if (a_alive || c_alive) {
            Bob_shoots(a_alive, c_alive);
            }
            else { winner = 2; }
        }
        if (c_alive) {
            if (a_alive || b_alive) {
            Charlie_shoots(a_alive, b_alive);
            }
            else { winner = 3; }
        }
    }
    return winner
}




/* Implementation of the test driver for at_least_two_alive() */ 
void test_at_least_two_alive(void) {  
    cout << "Unit Testing 1: Function – at_least_two_alive()\n";    
    cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";  
    assert(true == at_least_two_alive(true, true, true));     
    cout << "Case passed ...\n";   
    cout << "Case 2: Aaron dead, Bob alive, Charlie alive\n";  
    assert(true == at_least_two_alive(false, true, true));     
    cout << "Case passed ...\n";   
    /* add test cases 4-6 below */  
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

}

void test_Aaron_shoots1(void) {
    cout << "Unit Testing 2: Function Aaron_shoots1(Bob_alive, Charlie_alive)\n";
    cout << "Case 1: Bob alive, Charlie alive\n";
    assert(true == Aaron_shoots1(true, true));
    cout << "Case passed ...\n";
    cout << "Case 2: Bob dead, Charlie alive\n";
    assert(true == Aaron_shoots1(false, true));
    cout << "Case passed ...\n";
    cout << "Case 3: Bob alive, Charlie dead\n";
    assert(true == Aaron_shoots1(true, false));
    cout << "Case passed ...\n";
    cout << "Case 4: Bob dead, Charlie dead\n";
    assert(true == Aaron_shoots1(false, false));
    cout << "Case passed ...\n";
}

void test_Bob_shoots(void) {
    cout << "Unit Testing 3: Function Bob_shoots(Aaron_alive, Charlie_alive)\n";
    cout << "Case 1: Aaron alive, Charlie alive\n";
    assert(true == Bob_shoots(true, true));
    cout << "Case passed ...\n";
    cout << "Case 2: Aaron dead, Charlie alive\n";
    assert(true == Bob_shoots(false, true));
    cout << "Case passed ...\n";
    cout << "Case 3: Aaron alive, Charlie dead\n";
    assert(true == Bob_shoots(true, false));
    cout << "Case passed ...\n";
    cout << "Case 4: Aaron dead, Charlie dead\n";
    assert(true == Bob_shoots(false, false));
    cout << "Case passed ...\n";
}

void test_Charlie_shoots(void) {
    cout << "Unit Testing 4: Function Charlie_shoots(Aaron_alive, Bob_alive)\n";
    cout << "Case 1: Aaron alive, Bob alive\n";
    assert(true == Charlie_shoots(true, true));
    cout << "Case passed ...\n";
    cout << "Case 2: Aaron dead, Bob alive\n";
    assert(true == Charlie_shoots(false, true));
    cout << "Case passed ...\n";
    cout << "Case 3: Aaron alive, Bob dead\n";
    assert(true == Charlie_shoots(true, false));
    cout << "Case passed ...\n";
    cout << "Case 4: Aaron dead, Bob dead\n";
    assert(true == Charlie_shoots(false, false));
    cout << "Case passed ...\n";
}

void test_Aaron_shoots2(void) {
    cout << "Unit Testing 5: Function Aaron_shoots2(Bob_alive, Charlie_alive)\n";
    cout << "Case 1: Bob alive, Charlie alive\n";
    cout << "    Aaron intentionally misses his first shot\n";
    assert(true == Aaron_shoots2(true, true));
    cout << "Case passed ...\n";
    cout << "Case 2: Bob dead, Charlie alive\n";
    assert(true == Aaron_shoots2(false, true));
    cout << "Case passed ...\n";
    cout << "Case 3: Bob alive, Charlie dead\n";
    assert(true == Aaron_shoots2(true, false));
    cout << "Case passed ...\n";
    cout << "Case 4: Bob dead, Charlie dead\n";
    assert(true == Aaron_shoots2(false, false));
    cout << "Case passed ...\n";
}