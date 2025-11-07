#include "casilla.h"

Casilla::Casilla(string nombre, TipoCasilla tipo, int posicion)
    : nombre(nombre), tipo(tipo), posicion(posicion) {
}

Casilla::~Casilla() {
}

string Casilla::getNombre() const {
    return nombre;
}

TipoCasilla Casilla::getTipo() const {
    return tipo;
}

int Casilla::getPosicion() const {
    return posicion;
}

string Casilla::getDescripcion() const {
    return nombre + " (Posición: " + to_string(posicion) + ")";
}