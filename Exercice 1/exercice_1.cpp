#include <iostream>
#include <thread>
using namespace std;

void fonction_thread_1(){
    cout << "Hello World ! Depuis le premier thread." << endl;
}

void fonction_thread_2(){
    cout << "Hello World ! Depuis le deuxième thread." << endl;
}

int main() {
    thread thread1(fonction_thread_1);
    thread thread2(fonction_thread_2);

    thread1.join();
    thread2.join();

    return 0;
}