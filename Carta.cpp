#include "Carta.h"
#include "Jugador.h"
#include <iostream>

Carta::Carta(string desc, TipoAccionCarta tipo, int val)
    : descripcion(desc), tipoAccion(tipo), valor(val) {
}

Carta::~Carta() {
}

void Carta::ejecutar(Jugador* jugador) {
    cout << "\n>>> CARTA <<<" << endl;
    cout << descripcion << endl;
    
    switch (tipoAccion) {
        case RECIBIR_DINERO:
            jugador->recibirDinero(valor);
            break;
            
        case PAGAR_DINERO:
            jugador->pagarDinero(valor);
            break;
            
        case MOVER_A_POSICION:
            cout << jugador->getNombre() << " se mueve a la posicion " << valor << endl;
            jugador->moverA(valor);
            break;
            
        case AVANZAR_CASILLAS:
            cout << jugador->getNombre() << " avanza " << valor << " casillas." << endl;
            jugador->mover(valor);
            break;
            
        case RETROCEDER_CASILLAS:
            cout << jugador->getNombre() << " retrocede " << valor << " casillas." << endl;
            // Implementar retroceso (mover negativo)
            break;
            
        case IR_CARCEL:
            cout << jugador->getNombre() << " va a la carcel!" << endl;
            jugador->irACarcel();
            break;
            
        case SALIR_CARCEL_GRATIS:
            cout << jugador->getNombre() << " tiene una carta para salir de la carcel!" << endl;
            // Esta carta se guarda para uso posterior
            break;
            
        case PAGAR_POR_PROPIEDADES:
            cout << jugador->getNombre() << " debe pagar por sus propiedades." << endl;
            // Calcular pago segun casas y hoteles
            int numPropiedades = jugador->contarPropiedades();
            int total = numPropiedades * valor;
            jugador->pagarDinero(total);
            break;
    }
}

string Carta::getDescripcion() const {
    return descripcion;
}

TipoAccionCarta Carta::getTipoAccion() const {
    return tipoAccion;
}

int Carta::getValor() const {
    return valor;
}

void Carta::mostrar() const {
    cout << "Carta: " << descripcion << endl;
}