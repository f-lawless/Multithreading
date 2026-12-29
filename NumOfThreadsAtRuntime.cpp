#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <assert.h>
#include <algorithm>

void worker(int number){
    std::cout << "This is Worker Thread No. " << number << "\n";
}

int main(){
    std::vector<std::thread> workers;   

    unsigned int hardware_threads = std::thread::hardware_concurrency();

    // hardware_concurrency() is only a hint: the standard allows it to return 0
    // when the value is "not computable or well defined". That happens on some
    // containers and embedded targets. Without this guard the loop below runs
    // zero times, so the program starts no threads at all and silently does
    // nothing - which looks like the demo working.
    if(hardware_threads == 0){
        std::cout << "hardware_concurrency() returned 0, falling back to 2\n";
        hardware_threads = 2;
    }

    std::cout << hardware_threads << '\n';

    // i is unsigned to match hardware_threads: comparing an int against an
    // unsigned long is a -Wsign-compare warning under -Wall -Wextra.
    for(unsigned int i = 0; i < hardware_threads; i++){
        workers.emplace_back(std::thread(worker, static_cast<int>(i)));
    }

    std::for_each(workers.begin(), workers.end(), [](std::thread &t){
        assert(t.joinable());
        t.join();
    });

    return 0;
}
