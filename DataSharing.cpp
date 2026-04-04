#include <iostream>
#include <thread>
#include <mutex>

class SynchronizedCounter{
public:
    void increment(){
        std::lock_guard<std::mutex> lock(mutex_);
        count_++;
    }

    int getCount() const{
        std::lock_guard<std::mutex> lock(mutex_);
        return count_;
    }


private:
    mutable std::mutex mutex_;
    int count_ = 0;
};

int main(){

    SynchronizedCounter counter;

    std::thread t1([&counter]() {for(int i = 0; i < 10000; i++){ counter.increment(); }});
    std::thread t2([&counter]() {for(int i = 0; i < 10000; i++){ counter.increment(); }});

    t1.join();
    t2.join();

    std::cout << "Final counter with synchronization: " << counter.getCount() << '\n';

    return 0;
}