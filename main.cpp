# include <iostream> 
# include <stdlib.h> 
# include <assert.h> 
# include <ctime> 
using namespace std; 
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
void test_at_least_two_alive(void); 
/* This is a test driver for at_least_two_alive() */  
/*   
 * Add more prototypes for other test drivers below   
 */  
int main()  {  
    /*    
     * This is the main function    
     * ...   */  
    
} 

/* Implementation of at_least_two_alive() */ 
bool at_least_two_alive(bool a_alive, bool b_alive, bool c_alive) {        
    /* add the implementation below */
        if (a_alive && b_alive) {
        return true;
    }
    if (a_alive && c_alive) {
        return true;
    }
    if (b_alive && c_alive) {
        return true;
    }
    if (a_alive && b_alive && c_alive) {
        return true;
    }
    else {
        return false;
    }  
}
int shoot_target_result;
void Aaron_shoots1(bool& b_alive, bool& c_alive) {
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
}