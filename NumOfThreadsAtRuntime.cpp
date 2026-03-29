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

    unsigned long const hardware_threads = std::thread::hardware_concurrency();

    std::cout << hardware_threads << '\n';

    for(int i = 0; i<hardware_threads; i++){
        workers.emplace_back(std::thread(worker, i));
    }

    std::for_each(workers.begin(), workers.end(), [](std::thread &t){
        assert(t.joinable());
        t.join();
    });

    return 0;
}