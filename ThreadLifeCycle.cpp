#include <iostream>
#include <thread>
#include <chrono>

class Runnable{
private:
    std::string threadName;
public:
    Runnable(const std::string& name) : threadName(name) {};

    void operator() () const{
        std::cout << "Running " << threadName << "\n";
    }
};

int main(){

    // creating two runnable threads (from class)
    std::thread t1(Runnable("Thread-1"));
    std::thread t2(Runnable("Thread-2"));

    // creating a thread with lamda
    std::thread t3([]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        std::cout << "Lamda Thread\n";
    });
    
    t1.join(); // joined, meaning main() will terminate after they get terminated
    t2.join();
    
    t3.detach(); // detached, meaning it is now independent meaning main() doesn't have to wait for it to terminate
    
    std::cout << "END\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    return 0;
}