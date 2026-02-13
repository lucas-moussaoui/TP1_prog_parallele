#include <iostream>
#include <thread>

using namespace std;

void thread_pairs() {
    for (int i = 0; i <= 1000; i++) {
        if (i%2 == 0) {
            cout << i << endl;
        }
    }
}

void thread_impairs() {
    for (int i = 0; i <= 1000; i++) {
        if (i%2 != 0) {
            cout << i << endl;
        }
    }
}

int main() {
    thread t1(thread_pairs);
    thread t2(thread_impairs);

    t1.join();
    t2.join();

    return 0;
}