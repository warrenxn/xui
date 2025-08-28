// #include <iostream>
// #include <chrono>
// #include <thread>
// #include "simulator.h"
// #include "console_log.h"
#include "simulator_if.h"

extern "C" void test(void);

int main(int argc, char* argv[]){
    simulator_init();
    test();
    simulator_deinit();
    return 0;
}

