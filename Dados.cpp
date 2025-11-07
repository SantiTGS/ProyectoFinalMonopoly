#include "Dados.h"
#include <cstdlib>
#include <ctime>

Dados::Dados() : dado1(0), dado2(0), esDoble(false) {
    srand(time(0));
}

int Dados::lanzar() {
    dado1 = (rand() % 6) + 1;
    dado2 = (rand() % 6) + 1;
    esDoble = (dado1 == dado2);
    return dado1 + dado2;
}

int Dados::getDado1() const {
    return dado1;
}

int Dados::getDado2() const {
    return dado2;
}

int Dados::getTotal() const {
    return dado1 + dado2;
}

bool Dados::sonDobles() const {
    return esDoble;
}