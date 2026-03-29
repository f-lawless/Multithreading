#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <algorithm>
#include <assert.h>

void worker(int number){
    std::cout << "This is worker thread no. " << number << '\n';
}

int main(){
    std::vector<std::thread> workers;

    for(int i = 0; i<10; i++){
        std::thread t = std::thread(worker, i);
        workers.push_back(std::move(t)); // if we didn't "move" threads into the vector then they would have got destructed at the end of scope
    }

    std::for_each(workers.begin(), workers.end(), [](std::thread &t){
        assert(t.joinable());
        t.join(); // for each and every thread in the vector, we are calling join()
    });
    return 0;
}