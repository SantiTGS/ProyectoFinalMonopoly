#include "RegistroPropiedadesHash.h"
#include "Jugador.h"
#include <iostream>

RegistroPropiedades::RegistroPropiedades() {
}

RegistroPropiedades::~RegistroPropiedades() {
    // No eliminamos las propiedades aqui, solo limpiamos el registro
    propiedades.clear();
    propiedadesPorPos.clear();
}

void RegistroPropiedades::registrarPropiedad(Propiedad* prop) {
    if (prop == nullptr) return;

    string nombre = prop->getNombre();
    int posicion = prop->getPosicion();

    // Verificar que no exista ya
    if (propiedades.find(nombre) != propiedades.end()) {
        cout << "Advertencia: Propiedad '" << nombre << "' ya registrada." << endl;
        return;
    }

    // Registrar por nombre y por posicion (acceso O(1))
    propiedades[nombre] = prop;
    propiedadesPorPos[posicion] = prop;

    // cout << "Propiedad registrada: " << nombre << " (Pos: " << posicion << ")" << endl;
}

Propiedad* RegistroPropiedades::buscarPorNombre(string nombre) {
    auto it = propiedades.find(nombre);

    if (it != propiedades.end()) {
        return it->second;
    }

    return nullptr;
}

Propiedad* RegistroPropiedades::buscarPorPosicion(int posicion) {
    auto it = propiedadesPorPos.find(posicion);

    if (it != propiedadesPorPos.end()) {
        return it->second;
    }

    return nullptr;
}

vector<Propiedad*> RegistroPropiedades::obtenerPropiedadesDe(Jugador* jugador) {
    vector<Propiedad*> resultado;

    if (jugador == nullptr) return resultado;

    // Iterar sobre todas las propiedades
    for (auto& par : propiedades) {
        Propiedad* prop = par.second;

        if (prop->getDueno() == jugador) {
            resultado.push_back(prop);
        }
    }

    return resultado;
}

vector<Propiedad*> RegistroPropiedades::obtenerPropiedadesPorColor(ColorPropiedad color) {
    vector<Propiedad*> resultado;

    for (auto& par : propiedades) {
        Propiedad* prop = par.second;

        if (prop->getColor() == color) {
            resultado.push_back(prop);
        }
    }

    return resultado;
}

vector<Propiedad*> RegistroPropiedades::obtenerDisponibles() {
    vector<Propiedad*> resultado;

    for (auto& par : propiedades) {
        Propiedad* prop = par.second;

        if (prop->estaDisponible()) {
            resultado.push_back(prop);
        }
    }

    return resultado;
}

int RegistroPropiedades::contarPropiedades() const {
    return propiedades.size();
}

bool RegistroPropiedades::existe(string nombre) const {
    return propiedades.find(nombre) != propiedades.end();
}

void RegistroPropiedades::mostrarTodas() const {
    if (propiedades.empty()) {
        cout << "No hay propiedades registradas." << endl;
        return;
    }

    cout << "\n========== REGISTRO DE PROPIEDADES ==========" << endl;
    cout << "Total: " << propiedades.size() << " propiedades\n" << endl;

    for (auto& par : propiedades) {
        Propiedad* prop = par.second;
        cout << "[" << prop->getPosicion() << "] " << prop->getDescripcion() << endl;
    }

    cout << "=============================================" << endl;
}

void RegistroPropiedades::liberarTodas() {
    for (auto& par : propiedades) {
        Propiedad* prop = par.second;
        prop->liberar();
    }

    cout << "Todas las propiedades han sido liberadas." << endl;
}