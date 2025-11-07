#include "casilla.h"
#include "jugador.h"
#include <iostream>
#include "TiposCasilla.h"

// ============= CASILLA SALIDA =============
CasillaSalida::CasillaSalida(int posicion)
    : Casilla("Salida (GO)", SALIDA, posicion), 
      bonoPasar(200), bonoLlegar(400) {
}

void CasillaSalida::accionAlCaer(Jugador* jugador) {
    cout << jugador->getNombre() << " cayó en la Salida!" << endl;
    jugador->recibirDinero(bonoLlegar);
    cout << "Recibe $" << bonoLlegar << endl;
}

int CasillaSalida::getBonoPasar() const {
    return bonoPasar;
}

// ============= CASILLA PARKING =============
CasillaParking::CasillaParking(int posicion)
    : Casilla("Parking Gratis", PARKING_GRATIS, posicion) {
}

void CasillaParking::accionAlCaer(Jugador* jugador) {
    cout << jugador->getNombre() << " está en Parking Gratis. ¡A descansar!" << endl;
}

// ============= CASILLA CARCEL =============
CasillaCarcel::CasillaCarcel(int posicion)
    : Casilla("Cárcel (Visitando)", CARCEL, posicion) {
}

void CasillaCarcel::accionAlCaer(Jugador* jugador) {
    if (!jugador->estaEnCarcel()) {
        cout << jugador->getNombre() << " está solo visitando la cárcel." << endl;
    }
}

// ============= CASILLA IR A CARCEL =============
CasillaIrCarcel::CasillaIrCarcel(int posicion)
    : Casilla("Ve a la Cárcel", IR_A_CARCEL, posicion) {
}

void CasillaIrCarcel::accionAlCaer(Jugador* jugador) {
    cout << jugador->getNombre() << " debe ir a la cárcel!" << endl;
    jugador->irACarcel();
}

// ============= CASILLA IMPUESTO =============
CasillaImpuesto::CasillaImpuesto(string nombre, int posicion, int monto)
    : Casilla(nombre, IMPUESTO, posicion), monto(monto) {
}

void CasillaImpuesto::accionAlCaer(Jugador* jugador) {
    cout << jugador->getNombre() << " debe pagar " << nombre << ": $" << monto << endl;
    jugador->pagarDinero(monto);
}

int CasillaImpuesto::getMonto() const {
    return monto;
}

// ============= CASILLA ARCA COMUNAL =============
CasillaArcaComunal::CasillaArcaComunal(int posicion)
    : Casilla("Arca Comunal", ARCA_COMUNAL, posicion) {
}

void CasillaArcaComunal::accionAlCaer(Jugador* jugador) {
    cout << jugador->getNombre() << " sacó una carta de Arca Comunal!" << endl;
    // La lógica de sacar carta se implementará con el MazoCartas
}

// ============= CASILLA CASUALIDAD =============
CasillaCasualidad::CasillaCasualidad(int posicion)
    : Casilla("Casualidad", CASUALIDAD, posicion) {
}

void CasillaCasualidad::accionAlCaer(Jugador* jugador) {
    cout << jugador->getNombre() << " sacó una carta de Casualidad!" << endl;
    // La lógica de sacar carta se implementará con el MazoCartas
}