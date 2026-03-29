#include <iostream>
#include <thread>
#include <chrono>

void Daemon(){
    while(1){
        std::cout << "No one can kill Daemon Thread except when process is terminated\n";
        std::this_thread::sleep_for(std::chrono::microseconds(1000));
    }
}

int main(){
    std::thread t1(Daemon);

    //running in the background
    t1.detach();

    std::this_thread::sleep_for(std::chrono::microseconds(5000));

    return 0;
}