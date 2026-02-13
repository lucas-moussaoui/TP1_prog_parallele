#include <iostream>
#include <mutex>
#include <thread>

using namespace std;
mutex m1;
mutex m2;

void thread_pairs() {
    for (int i = 0; i < 1000; i+= 2) {
        m2.lock();
        cout << i << endl;
        m1.unlock();
    }
}

void thread_impairs() {
    for (int j = 1; j < 1000; j+= 2) {
        m1.lock();
        cout << j << endl;
        m2.unlock();
    }
}

int main() {

    m2.lock();
    thread t1(thread_pairs);
    thread t2(thread_impairs);

    t1.join();
    t2.join();
}