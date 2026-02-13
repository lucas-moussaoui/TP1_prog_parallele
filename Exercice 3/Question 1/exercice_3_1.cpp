#include <iostream>
using namespace std;

int sommeSequentielle(int* T, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        total += T[i];
    }
    return total;
}

int main() {
    int taille = 10;
    int tab[10] = { 1, 3, 5, 6, 7, 8, 9, 10, 11, 64};
    cout << sommeSequentielle(tab, taille) << endl;
}