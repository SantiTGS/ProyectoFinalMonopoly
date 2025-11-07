#include "Banco.h"
#include <iostream>

Banco::Banco(int dineroInicial) 
    : dineroTotal(dineroInicial), casasDisponibles(32), 
      hotelesDisponibles(12), bonoPasarSalida(200) {
    
    registro = new RegistroPropiedades();
    cout << "Banco inicializado con $" << dineroTotal << endl;
    cout << "Casas disponibles: " << casasDisponibles << endl;
    cout << "Hoteles disponibles: " << hotelesDisponibles << endl;
}

Banco::~Banco() {
    delete registro;
}

// ========== TRANSACCIONES DE DINERO ==========
void Banco::pagarAJugador(Jugador* jugador, int monto) {
    if (jugador == nullptr || monto <= 0) return;
    
    if (dineroTotal >= monto) {
        dineroTotal -= monto;
        jugador->recibirDinero(monto);
        cout << "Banco paga $" << monto << " a " << jugador->getNombre() << endl;
    } else {
        cout << "Banco sin fondos suficientes! (tiene $" << dineroTotal << ")" << endl;
    }
}

void Banco::recibirDeJugador(Jugador* jugador, int monto) {
    if (jugador == nullptr || monto <= 0) return;
    
    if (jugador->pagarDinero(monto)) {
        dineroTotal += monto;
        cout << "Banco recibe $" << monto << " de " << jugador->getNombre() << endl;
    }
}

void Banco::pagarBonoPasarSalida(Jugador* jugador) {
    if (jugador == nullptr) return;
    pagarAJugador(jugador, bonoPasarSalida);
}

void Banco::pagarBonoCaerSalida(Jugador* jugador) {
    if (jugador == nullptr) return;
    pagarAJugador(jugador, bonoPasarSalida * 2);
}

// ========== GESTION DE PROPIEDADES ==========
bool Banco::venderPropiedad(Propiedad* propiedad, Jugador* jugador) {
    if (propiedad == nullptr || jugador == nullptr) return false;
    
    if (!propiedad->estaDisponible()) {
        cout << "Esta propiedad ya tiene dueno." << endl;
        return false;
    }
    
    int precio = propiedad->getPrecioCompra();
    
    if (jugador->getDinero() < precio) {
        cout << jugador->getNombre() << " no tiene suficiente dinero." << endl;
        return false;
    }
    
    if (jugador->pagarDinero(precio)) {
        dineroTotal += precio;
        propiedad->comprar(jugador);
        cout << "Banco vendio " << propiedad->getNombre() << " a " 
             << jugador->getNombre() << endl;
        return true;
    }
    
    return false;
}

bool Banco::comprarPropiedad(Propiedad* propiedad, Jugador* jugador) {
    if (propiedad == nullptr || jugador == nullptr) return false;
    
    if (propiedad->getDueno() != jugador) {
        cout << "Esta propiedad no pertenece a " << jugador->getNombre() << endl;
        return false;
    }
    
    int valorHipoteca = propiedad->getPrecioCompra() / 2;
    pagarAJugador(jugador, valorHipoteca);
    propiedad->liberar();
    
    cout << "Banco compro " << propiedad->getNombre() 
         << " por $" << valorHipoteca << endl;
    
    return true;
}

void Banco::registrarPropiedad(Propiedad* propiedad) {
    if (propiedad == nullptr) return;
    registro->registrarPropiedad(propiedad);
}

RegistroPropiedades* Banco::getRegistro() {
    return registro;
}

// ========== GESTION DE CASAS Y HOTELES ==========
bool Banco::venderCasa(Jugador* jugador, Propiedad* propiedad) {
    if (jugador == nullptr || propiedad == nullptr) return false;
    
    if (casasDisponibles <= 0) {
        cout << "No hay casas disponibles en el banco!" << endl;
        return false;
    }
    
    if (propiedad->getDueno() != jugador) {
        cout << "No eres dueno de esta propiedad." << endl;
        return false;
    }
    
    if (propiedad->construirCasa()) {
        casasDisponibles--;
        cout << "Casa vendida. Casas disponibles en banco: " 
             << casasDisponibles << endl;
        return true;
    }
    
    return false;
}

bool Banco::venderHotel(Jugador* jugador, Propiedad* propiedad) {
    if (jugador == nullptr || propiedad == nullptr) return false;
    
    if (hotelesDisponibles <= 0) {
        cout << "No hay hoteles disponibles en el banco!" << endl;
        return false;
    }
    
    if (propiedad->getDueno() != jugador) {
        cout << "No eres dueno de esta propiedad." << endl;
        return false;
    }
    
    if (propiedad->construirHotel()) {
        hotelesDisponibles--;
        casasDisponibles += 4;  // Devolver 4 casas al banco
        cout << "Hotel vendido. Hoteles disponibles: " << hotelesDisponibles << endl;
        cout << "4 casas devueltas al banco. Total: " << casasDisponibles << endl;
        return true;
    }
    
    return false;
}

void Banco::comprarCasas(Jugador* jugador, Propiedad* propiedad, int cantidad) {
    if (jugador == nullptr || propiedad == nullptr || cantidad <= 0) return;
    
    int casasActuales = propiedad->getNumCasas();
    
    if (casasActuales < cantidad) {
        cout << "La propiedad no tiene tantas casas." << endl;
        return;
    }
    
    int valorDevolucion = (propiedad->getPrecioCasa() / 2) * cantidad;
    pagarAJugador(jugador, valorDevolucion);
    casasDisponibles += cantidad;
    
    cout << jugador->getNombre() << " vendio " << cantidad 
         << " casa(s) al banco por $" << valorDevolucion << endl;
}

void Banco::comprarHotel(Jugador* jugador, Propiedad* propiedad) {
    if (jugador == nullptr || propiedad == nullptr) return;
    
    if (propiedad->getNumHoteles() <= 0) {
        cout << "La propiedad no tiene hotel." << endl;
        return;
    }
    
    int valorDevolucion = (propiedad->getPrecioCasa() * 5) / 2;  // 50% del precio
    pagarAJugador(jugador, valorDevolucion);
    hotelesDisponibles++;
    
    cout << jugador->getNombre() << " vendio hotel al banco por $" 
         << valorDevolucion << endl;
}

// ========== QUIEBRA ==========
void Banco::gestionarQuiebra(Jugador* jugador, Jugador* acreedor) {
    if (jugador == nullptr) return;
    
    cout << "\n>>> GESTIONANDO QUIEBRA DE " << jugador->getNombre() << " <<<" << endl;
    
    vector<Propiedad*> propiedades = jugador->getPropiedades();
    
    if (acreedor == nullptr) {
        // Quiebra ante el banco - propiedades vuelven al banco
        cout << "Quiebra ante el banco. Propiedades liberadas." << endl;
        
        for (Propiedad* prop : propiedades) {
            prop->liberar();
            cout << "  - " << prop->getNombre() << " liberada." << endl;
        }
    } else {
        // Quiebra ante otro jugador - propiedades van al acreedor
        cout << "Quiebra ante " << acreedor->getNombre() 
             << ". Propiedades transferidas." << endl;
        
        for (Propiedad* prop : propiedades) {
            prop->liberar();
            prop->comprar(acreedor);
            cout << "  - " << prop->getNombre() << " transferida a " 
                 << acreedor->getNombre() << endl;
        }
        
        // Transferir dinero restante
        int dineroRestante = jugador->getDinero();
        if (dineroRestante > 0) {
            jugador->pagarDinero(dineroRestante);
            acreedor->recibirDinero(dineroRestante);
        }
    }
    
    jugador->declararQuiebra();
}

// ========== INFORMACION ==========
int Banco::getDinero() const {
    return dineroTotal;
}

int Banco::getCasasDisponibles() const {
    return casasDisponibles;
}

int Banco::getHotelesDisponibles() const {
    return hotelesDisponibles;
}

void Banco::mostrarEstado() const {
    cout << "\n========== ESTADO DEL BANCO ==========" << endl;
    cout << "Dinero en banco: $" << dineroTotal << endl;
    cout << "Casas disponibles: " << casasDisponibles << "/32" << endl;
    cout << "Hoteles disponibles: " << hotelesDisponibles << "/12" << endl;
    
    vector<Propiedad*> disponibles = registro->obtenerDisponibles();
    cout << "Propiedades sin dueno: " << disponibles.size() << endl;
    
    cout << "======================================" << endl;
}

void Banco::mostrarPropiedadesDisponibles() const {
    cout << "\n>>> PROPIEDADES DISPONIBLES PARA COMPRA <<<" << endl;
    
    vector<Propiedad*> disponibles = registro->obtenerDisponibles();
    
    if (disponibles.empty()) {
        cout << "No hay propiedades disponibles." << endl;
        return;
    }
    
    for (Propiedad* prop : disponibles) {
        cout << "  [" << prop->getPosicion() << "] " 
             << prop->getNombre() << " - $" << prop->getPrecioCompra() << endl;
    }
}

int Banco::calcularPatrimonio(Jugador* jugador) const {
    if (jugador == nullptr) return 0;
    
    int patrimonio = jugador->getDinero();
    
    vector<Propiedad*> propiedades = jugador->getPropiedades();
    
    for (Propiedad* prop : propiedades) {
        // Valor de la propiedad
        patrimonio += prop->getPrecioCompra();
        
        // Valor de construcciones
        patrimonio += prop->getNumCasas() * prop->getPrecioCasa();
        patrimonio += prop->getNumHoteles() * (prop->getPrecioCasa() * 5);
    }
    
    return patrimonio;
}