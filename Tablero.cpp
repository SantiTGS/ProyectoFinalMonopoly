#include "Tablero.h"
#include "TiposCasilla.h"
#include "Propiedad.h"
#include <iostream>

Tablero::Tablero() : inicio(nullptr), numCasillas(0) {
    crearTablero();  // Crear las 40 casillas automaticamente
}

Tablero::~Tablero() {
    destruirTablero();
}

void Tablero::destruirTablero() {
    if (inicio == nullptr) return;

    NodoCasilla* actual = inicio;
    NodoCasilla* siguiente;

    // Romper el enlace circular
    inicio->anterior->siguiente = nullptr;

    // Eliminar todos los nodos
    while (actual != nullptr) {
        siguiente = actual->siguiente;
        delete actual->casilla;  // Eliminar la casilla
        delete actual;           // Eliminar el nodo
        actual = siguiente;
    }

    inicio = nullptr;
    numCasillas = 0;
    indice.clear();
}

void Tablero::insertarCasilla(Casilla* casilla) {
    NodoCasilla* nuevo = new NodoCasilla(casilla);

    if (inicio == nullptr) {
        // Primera casilla - enlace circular consigo misma
        inicio = nuevo;
        nuevo->siguiente = nuevo;
        nuevo->anterior = nuevo;
    } else {
        // Insertar al final (antes del inicio)
        NodoCasilla* ultimo = inicio->anterior;

        nuevo->siguiente = inicio;
        nuevo->anterior = ultimo;
        ultimo->siguiente = nuevo;
        inicio->anterior = nuevo;
    }

    // Agregar al indice para busqueda rapida
    indice[casilla->getPosicion()] = nuevo;
    numCasillas++;
}

Casilla* Tablero::obtenerCasilla(int posicion) {
    if (posicion < 0 || posicion >= 40) {
        return nullptr;
    }

    // Busqueda rapida por indice
    auto it = indice.find(posicion);
    if (it != indice.end()) {
        return it->second->casilla;
    }

    return nullptr;
}

Casilla* Tablero::avanzarDesde(int posicionActual, int pasos) {
    if (inicio == nullptr || pasos < 0) return nullptr;

    NodoCasilla* actual = indice[posicionActual];

    // Avanzar N pasos
    for (int i = 0; i < pasos; i++) {
        actual = actual->siguiente;
    }

    return actual->casilla;
}

Casilla* Tablero::retrocederDesde(int posicionActual, int pasos) {
    if (inicio == nullptr || pasos < 0) return nullptr;

    NodoCasilla* actual = indice[posicionActual];

    // Retroceder N pasos
    for (int i = 0; i < pasos; i++) {
        actual = actual->anterior;
    }

    return actual->casilla;
}

int Tablero::getNumCasillas() const {
    return numCasillas;
}

Casilla* Tablero::buscarCasillaPorNombre(string nombre) {
    if (inicio == nullptr) return nullptr;

    NodoCasilla* actual = inicio;

    do {
        if (actual->casilla->getNombre() == nombre) {
            return actual->casilla;
        }
        actual = actual->siguiente;
    } while (actual != inicio);

    return nullptr;
}

void Tablero::mostrarTablero() const {
    if (inicio == nullptr) {
        cout << "El tablero esta vacio." << endl;
        return;
    }

    cout << "\n========== TABLERO DE MONOPOLY ==========" << endl;

    NodoCasilla* actual = inicio;
    int contador = 0;

    do {
        cout << "[" << actual->casilla->getPosicion() << "] "
             << actual->casilla->getNombre() << endl;
        actual = actual->siguiente;
        contador++;
    } while (actual != inicio && contador < 40);

    cout << "==========================================" << endl;
    cout << "Total de casillas: " << numCasillas << endl;
}

void Tablero::crearTablero() {
    // ========== LAS 40 CASILLAS DEL MONOPOLY ==========

    // Posicion 0: SALIDA
    insertarCasilla(new CasillaSalida(0));

    // Posicion 1: Mediterranean Avenue (Marron)
    Propiedad* prop1 = new Propiedad("Mediterranean Avenue", 1, 60, 2, MARRON, 50);
    insertarCasilla(prop1);

    // Posicion 2: Arca Comunal
    insertarCasilla(new CasillaArcaComunal(2));

    // Posicion 3: Baltic Avenue (Marron)
    Propiedad* prop3 = new Propiedad("Baltic Avenue", 3, 60, 4, MARRON, 50);
    insertarCasilla(prop3);

    // Posicion 4: Impuesto sobre la Renta
    insertarCasilla(new CasillaImpuesto("Impuesto sobre la Renta", 4, 200));

    // Posicion 5: Reading Railroad (Estacion)
    Propiedad* prop5 = new Propiedad("Reading Railroad", 5, 200, PROP_ESTACION);
    insertarCasilla(prop5);

    // Posicion 6: Oriental Avenue (Celeste)
    Propiedad* prop6 = new Propiedad("Oriental Avenue", 6, 100, 6, CELESTE, 50);
    insertarCasilla(prop6);

    // Posicion 7: Casualidad
    insertarCasilla(new CasillaCasualidad(7));

    // Posicion 8: Vermont Avenue (Celeste)
    Propiedad* prop8 = new Propiedad("Vermont Avenue", 8, 100, 6, CELESTE, 50);
    insertarCasilla(prop8);

    // Posicion 9: Connecticut Avenue (Celeste)
    Propiedad* prop9 = new Propiedad("Connecticut Avenue", 9, 120, 8, CELESTE, 50);
    insertarCasilla(prop9);

    // Posicion 10: CARCEL (solo visitando)
    insertarCasilla(new CasillaCarcel(10));

    // Posicion 11: St. Charles Place (Rosa)
    Propiedad* prop11 = new Propiedad("St. Charles Place", 11, 140, 10, ROSA, 100);
    insertarCasilla(prop11);

    // Posicion 12: Compania Electrica (Servicio)
    Propiedad* prop12 = new Propiedad("Electric Company", 12, 150, PROP_SERVICIO);
    insertarCasilla(prop12);

    // Posicion 13: States Avenue (Rosa)
    Propiedad* prop13 = new Propiedad("States Avenue", 13, 140, 10, ROSA, 100);
    insertarCasilla(prop13);

    // Posicion 14: Virginia Avenue (Rosa)
    Propiedad* prop14 = new Propiedad("Virginia Avenue", 14, 160, 12, ROSA, 100);
    insertarCasilla(prop14);

    // Posicion 15: Pennsylvania Railroad (Estacion)
    Propiedad* prop15 = new Propiedad("Pennsylvania Railroad", 15, 200, PROP_ESTACION);
    insertarCasilla(prop15);

    // Posicion 16: St. James Place (Naranja)
    Propiedad* prop16 = new Propiedad("St. James Place", 16, 180, 14, NARANJA, 100);
    insertarCasilla(prop16);

    // Posicion 17: Arca Comunal
    insertarCasilla(new CasillaArcaComunal(17));

    // Posicion 18: Tennessee Avenue (Naranja)
    Propiedad* prop18 = new Propiedad("Tennessee Avenue", 18, 180, 14, NARANJA, 100);
    insertarCasilla(prop18);

    // Posicion 19: New York Avenue (Naranja)
    Propiedad* prop19 = new Propiedad("New York Avenue", 19, 200, 16, NARANJA, 100);
    insertarCasilla(prop19);

    // Posicion 20: PARKING GRATIS
    insertarCasilla(new CasillaParking(20));

    // Posicion 21: Kentucky Avenue (Rojo)
    Propiedad* prop21 = new Propiedad("Kentucky Avenue", 21, 220, 18, ROJO, 150);
    insertarCasilla(prop21);

    // Posicion 22: Casualidad
    insertarCasilla(new CasillaCasualidad(22));

    // Posicion 23: Indiana Avenue (Rojo)
    Propiedad* prop23 = new Propiedad("Indiana Avenue", 23, 220, 18, ROJO, 150);
    insertarCasilla(prop23);

    // Posicion 24: Illinois Avenue (Rojo)
    Propiedad* prop24 = new Propiedad("Illinois Avenue", 24, 240, 20, ROJO, 150);
    insertarCasilla(prop24);

    // Posicion 25: B&O Railroad (Estacion)
    Propiedad* prop25 = new Propiedad("B&O Railroad", 25, 200, PROP_ESTACION);
    insertarCasilla(prop25);

    // Posicion 26: Atlantic Avenue (Amarillo)
    Propiedad* prop26 = new Propiedad("Atlantic Avenue", 26, 260, 22, AMARILLO, 150);
    insertarCasilla(prop26);

    // Posicion 27: Ventnor Avenue (Amarillo)
    Propiedad* prop27 = new Propiedad("Ventnor Avenue", 27, 260, 22, AMARILLO, 150);
    insertarCasilla(prop27);

    // Posicion 28: Compania de Agua (Servicio)
    Propiedad* prop28 = new Propiedad("Water Works", 28, 150, PROP_SERVICIO);
    insertarCasilla(prop28);

    // Posicion 29: Marvin Gardens (Amarillo)
    Propiedad* prop29 = new Propiedad("Marvin Gardens", 29, 280, 24, AMARILLO, 150);
    insertarCasilla(prop29);

    // Posicion 30: VE A LA CARCEL
    insertarCasilla(new CasillaIrCarcel(30));

    // Posicion 31: Pacific Avenue (Verde)
    Propiedad* prop31 = new Propiedad("Pacific Avenue", 31, 300, 26, VERDE, 200);
    insertarCasilla(prop31);

    // Posicion 32: North Carolina Avenue (Verde)
    Propiedad* prop32 = new Propiedad("North Carolina Avenue", 32, 300, 26, VERDE, 200);
    insertarCasilla(prop32);

    // Posicion 33: Arca Comunal
    insertarCasilla(new CasillaArcaComunal(33));

    // Posicion 34: Pennsylvania Avenue (Verde)
    Propiedad* prop34 = new Propiedad("Pennsylvania Avenue", 34, 320, 28, VERDE, 200);
    insertarCasilla(prop34);

    // Posicion 35: Short Line Railroad (Estacion)
    Propiedad* prop35 = new Propiedad("Short Line", 35, 200, PROP_ESTACION);
    insertarCasilla(prop35);

    // Posicion 36: Casualidad
    insertarCasilla(new CasillaCasualidad(36));

    // Posicion 37: Park Place (Azul)
    Propiedad* prop37 = new Propiedad("Park Place", 37, 350, 35, AZUL, 200);
    insertarCasilla(prop37);

    // Posicion 38: Impuesto de Lujo
    insertarCasilla(new CasillaImpuesto("Impuesto de Lujo", 38, 100));

    // Posicion 39: Boardwalk (Azul)
    Propiedad* prop39 = new Propiedad("Boardwalk", 39, 400, 50, AZUL, 200);
    insertarCasilla(prop39);

    cout << "Tablero completo creado con 40 casillas!" << endl;
}