#include <iostream>
#include <thread>
#include <vector>
using namespace std;

class Matrice {
    private: 
        int taille;
        int** data;
    public:
        Matrice(int taille);
        Matrice mult( Matrice B);
        void Afficher();
        void Modifier(void* nouvelle_data);
        int** get_data();
        void set_data(int valeur, int ligne, int colonne);
};

int** Matrice::get_data(){
    return this->data;
}

void Matrice::set_data(int valeur, int ligne, int colonne){
    this->data[ligne][colonne] = valeur;
}

void Matrice::Afficher(){
    for(int i=0; i<taille; i++){
        for(int j=0; j<taille; j++){
            cout << data[i][j] << ",";
        }
        cout << endl;
    }
}

void Matrice::Modifier(void* nouvelle_data) {
    int* tab = (int*)nouvelle_data;
    for(int i = 0; i < taille; i++) {
        for(int j = 0; j < taille; j++) {
            data[i][j] = tab[i * taille + j];
        }
    }
}

Matrice::Matrice(int taille){
    this->taille = taille;
    data = new int*[taille];
    for(int i=0; i<taille; i++){
        data[i] = new int[taille];
        for(int j=0; j<taille; j++){
            data[i][j] = 0;
        }
    }
}

void calcul_valeur(Matrice A, Matrice B, Matrice& M, int taille, int colonne, int ligne){
    int compteur = 0;
    int** data_a = A.get_data();
    int** data_b = B.get_data();
    for(int h = 0; h<taille; h++){
        compteur += data_a[ligne][h] * data_b[h][colonne];
    }
    M.set_data(compteur, ligne, colonne);
}

Matrice Matrice::mult(Matrice B){
    Matrice M(taille);
    if(taille != B.taille){
        cout << "La multiplicaiton est impossible car les tailles sont différentes" << endl;
    }
    int nbThread = taille * taille;
    vector<thread> lesThreads;

    for(int i = 0; i<taille; i++){
        for(int j = 0; j<taille; j++){
            lesThreads.push_back(thread(calcul_valeur, *this, B, ref(M), taille, j, i));
        }
    }

    for(int i = 0; i<lesThreads.size(); i++){
        lesThreads[i].join();
    }

    return M;
}

int main() {
    Matrice A(10);
    Matrice B(10);

    int dataA[10][10] = {
    {8, 3, 1, 7, 4, 0, 9, 2, 5, 6},
    {2, 0, 4, 8, 3, 1, 7, 5, 9, 0},
    {6, 7, 2, 9, 0, 4, 8, 1, 3, 5},
    {1, 5, 9, 3, 6, 8, 2, 0, 4, 7},
    {0, 4, 8, 2, 5, 7, 1, 9, 6, 3},
    {9, 2, 6, 0, 7, 3, 5, 8, 1, 4},
    {3, 1, 5, 6, 9, 2, 0, 7, 4, 8},
    {7, 8, 0, 4, 1, 5, 6, 3, 2, 9},
    {4, 6, 3, 1, 8, 9, 7, 4, 0, 2},
    {5, 9, 7, 5, 2, 6, 4, 1, 8, 0}
    };

    int dataB[10][10] = {
    {1, 9, 0, 4, 7, 2, 8, 5, 3, 6},
    {5, 3, 8, 1, 0, 6, 9, 4, 7, 2},
    {2, 7, 4, 9, 3, 5, 0, 8, 1, 6},
    {6, 0, 1, 7, 8, 4, 2, 9, 5, 3},
    {9, 4, 6, 2, 5, 1, 3, 0, 8, 7},
    {0, 8, 3, 5, 1, 7, 6, 2, 9, 4},
    {4, 2, 9, 0, 6, 3, 7, 1, 5, 8},
    {8, 5, 7, 3, 9, 0, 1, 6, 4, 2},
    {3, 6, 2, 8, 4, 9, 5, 7, 0, 1},
    {7, 1, 5, 6, 2, 8, 4, 3, 6, 9}
    };

    A.Modifier(dataA);
    B.Modifier(dataB);

    A.Afficher();
    B.Afficher();

    Matrice C = A.mult(B);

    C.Afficher();
}