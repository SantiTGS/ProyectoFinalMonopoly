#include "MazoCartas.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>

MazoCartas::MazoCartas(string tipoDeMazo)
    : tipo(tipoDeMazo), numCartasOriginales(0) {
    srand(time(0));  // Inicializar semilla aleatoria
}

MazoCartas::~MazoCartas() {
    // Limpiar cartas en la pila
    while (!cartas.empty()) {
        Carta* c = cartas.top();
        cartas.pop();
        delete c;
    }

    // Limpiar cartas usadas
    while (!cartasUsadas.empty()) {
        Carta* c = cartasUsadas.front();
        cartasUsadas.pop();
        delete c;
    }
}

void MazoCartas::agregarCarta(Carta* carta) {
    if (carta == nullptr) return;

    cartas.push(carta);
    numCartasOriginales++;
}

Carta* MazoCartas::sacarCarta() {
    // Si no hay cartas, reciclar las usadas
    if (cartas.empty()) {
        cout << "Mazo vacio! Reciclando cartas usadas..." << endl;
        reciclarCartas();
    }

    if (cartas.empty()) {
        cout << "No hay cartas disponibles!" << endl;
        return nullptr;
    }

    // Sacar carta del tope (LIFO)
    Carta* carta = cartas.top();
    cartas.pop();

    // Agregar a cartas usadas (excepto salir de carcel)
    if (carta->getTipoAccion() != SALIR_CARCEL_GRATIS) {
        cartasUsadas.push(carta);
    }

    return carta;
}

void MazoCartas::devolverCarta(Carta* carta) {
    if (carta == nullptr) return;
    cartasUsadas.push(carta);
}

void MazoCartas::barajar() {
    if (cartas.empty()) return;

    // Convertir pila a vector
    vector<Carta*> temp;
    while (!cartas.empty()) {
        temp.push_back(cartas.top());
        cartas.pop();
    }

    // Barajar usando random_shuffle
    random_shuffle(temp.begin(), temp.end());

    // Volver a poner en la pila
    for (Carta* c : temp) {
        cartas.push(c);
    }

    cout << "Mazo '" << tipo << "' barajado!" << endl;
}

bool MazoCartas::estaVacio() const {
    return cartas.empty();
}

int MazoCartas::getCantidadCartas() const {
    return cartas.size();
}

string MazoCartas::getTipo() const {
    return tipo;
}

void MazoCartas::mostrarInfo() const {
    cout << "\n===== MAZO: " << tipo << " =====" << endl;
    cout << "Cartas disponibles: " << cartas.size() << endl;
    cout << "Cartas usadas: " << cartasUsadas.size() << endl;
    cout << "Total original: " << numCartasOriginales << endl;
    cout << "==============================" << endl;
}

void MazoCartas::reciclarCartas() {
    if (cartasUsadas.empty()) {
        cout << "No hay cartas usadas para reciclar." << endl;
        return;
    }

    // Pasar todas las cartas usadas de vuelta a la pila
    while (!cartasUsadas.empty()) {
        Carta* c = cartasUsadas.front();
        cartasUsadas.pop();
        cartas.push(c);
    }

    cout << "Cartas recicladas al mazo '" << tipo << "'" << endl;

    // Barajar el mazo completo
    barajar();
}

void MazoCartas::crearMazoArcaComunal() {
    cout << "Creando mazo de Arca Comunal..." << endl;

    // 16 cartas de Arca Comunal del Monopoly original
    agregarCarta(new Carta("Avanza hasta la Salida (GO). Cobra $200", MOVER_A_POSICION, 0));
    agregarCarta(new Carta("Error bancario a tu favor. Recibe $200", RECIBIR_DINERO, 200));
    agregarCarta(new Carta("Paga gastos medicos de $50", PAGAR_DINERO, 50));
    agregarCarta(new Carta("Venta de acciones. Recibe $50", RECIBIR_DINERO, 50));
    agregarCarta(new Carta("Fondo de seguros de vida. Recibe $100", RECIBIR_DINERO, 100));
    agregarCarta(new Carta("Paga gastos hospitalarios de $100", PAGAR_DINERO, 100));
    agregarCarta(new Carta("Paga prima de seguro de $50", PAGAR_DINERO, 50));
    agregarCarta(new Carta("Recibe $25 por servicios", RECIBIR_DINERO, 25));
    agregarCarta(new Carta("Recibe herencia de $100", RECIBIR_DINERO, 100));
    agregarCarta(new Carta("Cobras reembolso de impuestos. Recibe $20", RECIBIR_DINERO, 20));
    agregarCarta(new Carta("Es tu cumpleanos! Cada jugador te da $10", RECIBIR_DINERO, 50));
    agregarCarta(new Carta("Ve directamente a la carcel", IR_CARCEL, 0));
    agregarCarta(new Carta("Sal de la carcel gratis", SALIR_CARCEL_GRATIS, 0));
    agregarCarta(new Carta("Paga tasas escolares de $150", PAGAR_DINERO, 150));
    agregarCarta(new Carta("Recibe consultoria. Cobra $25", RECIBIR_DINERO, 25));
    agregarCarta(new Carta("Reparaciones en tus propiedades. Paga $40 por cada casa", PAGAR_POR_PROPIEDADES, 40));

    barajar();
}

void MazoCartas::crearMazoCasualidad() {
    cout << "Creando mazo de Casualidad..." << endl;

    // 16 cartas de Casualidad del Monopoly original
    agregarCarta(new Carta("Avanza hasta la Salida (GO). Cobra $200", MOVER_A_POSICION, 0));
    agregarCarta(new Carta("Avanza hasta Illinois Avenue", MOVER_A_POSICION, 24));
    agregarCarta(new Carta("Avanza hasta St. Charles Place", MOVER_A_POSICION, 11));
    agregarCarta(new Carta("Avanza hasta la estacion mas cercana", AVANZAR_CASILLAS, 0));
    agregarCarta(new Carta("Avanza hasta Reading Railroad", MOVER_A_POSICION, 5));
    agregarCarta(new Carta("Avanza hasta Boardwalk", MOVER_A_POSICION, 39));
    agregarCarta(new Carta("El banco te paga dividendo de $50", RECIBIR_DINERO, 50));
    agregarCarta(new Carta("Retrocede 3 espacios", RETROCEDER_CASILLAS, 3));
    agregarCarta(new Carta("Ve directamente a la carcel", IR_CARCEL, 0));
    agregarCarta(new Carta("Sal de la carcel gratis", SALIR_CARCEL_GRATIS, 0));
    agregarCarta(new Carta("Haz reparaciones en tus propiedades. $25 por casa, $100 por hotel", PAGAR_POR_PROPIEDADES, 25));
    agregarCarta(new Carta("Paga impuestos de $15", PAGAR_DINERO, 15));
    agregarCarta(new Carta("Has sido elegido presidente. Paga $50 a cada jugador", PAGAR_DINERO, 50));
    agregarCarta(new Carta("Tu edificio madura. Recibe $150", RECIBIR_DINERO, 150));
    agregarCarta(new Carta("Ganas concurso de belleza. Recibe $10", RECIBIR_DINERO, 10));
    agregarCarta(new Carta("Avanza hasta la casilla mas cercana de servicios", AVANZAR_CASILLAS, 0));

    barajar();
}
