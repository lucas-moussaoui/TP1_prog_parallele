#include <iostream>
#include <vector>
#include <thread>

using namespace std;

int sommeMultiThread(int* T, int taille, int nbBlock) {
    if (nbBlock > taille) {
        nbBlock = taille;
    }

    vector<thread> threads;
    vector<int> resultatParBlock(nbBlock, 0);
    int tailleBloc = taille / nbBlock;

    for (int i = 0; i < nbBlock; i++) {
        int debut = i * tailleBloc;
        int fin = debut + tailleBloc;

        if (i == nbBlock - 1) {
            fin = taille;
        }

        threads.push_back(thread([&resultatParBlock, i, debut, fin, T]() {
            int somme = 0;
            for (int j = debut; j < fin; j++) {
                somme += T[j];
            }
            resultatParBlock[i] = somme;
        }));
    }

    int sommeTotale = 0;
    for (int i = 0; i < nbBlock; i++) {
        threads[i].join();
        sommeTotale += resultatParBlock[i];
    }

    return sommeTotale;
}

int main() {
    const int taille = 13;
    int Tab[taille] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 2};
    int nbBlock = 3;

    cout << "Somme : " << sommeMultiThread(Tab, taille, nbBlock) << endl;

    return 0;
}