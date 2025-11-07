#ifndef REGISTROPROPIEDADES_H
#define REGISTROPROPIEDADES_H

#include "Propiedad.h"
#include <unordered_map>
#include <vector>
#include <string>
using namespace std;

/**
 * @brief TAD Registro de Propiedades - Hash Table
 * 
 * Estructura de acceso directo O(1) para gestionar todas las propiedades.
 * Usa unordered_map (tabla hash) para busqueda rapida por nombre.
 * 
 * Precondicion: Propiedades tienen nombres unicos
 * Postcondicion: Mantiene registro completo de todas las propiedades
 */
class RegistroPropiedades {
private:
    unordered_map<string, Propiedad*> propiedades;  // Hash table: nombre -> propiedad
    unordered_map<int, Propiedad*> propiedadesPorPos;  // Hash: posicion -> propiedad
    
public:
    /**
     * @brief Constructor
     * Precondicion: Ninguna
     * Postcondicion: Registro vacio creado
     */
    RegistroPropiedades();
    
    /**
     * @brief Destructor
     * Precondicion: Registro existe
     * Postcondicion: Memoria liberada (no elimina propiedades)
     */
    ~RegistroPropiedades();
    
    /**
     * @brief Registra una nueva propiedad
     * @param prop Propiedad a registrar
     * Precondicion: prop != nullptr, nombre unico
     * Postcondicion: Propiedad agregada al registro O(1)
     */
    void registrarPropiedad(Propiedad* prop);
    
    /**
     * @brief Busca una propiedad por nombre
     * @param nombre Nombre de la propiedad
     * @return Propiedad encontrada o nullptr
     * Precondicion: Registro inicializado
     * Postcondicion: Busqueda O(1)
     */
    Propiedad* buscarPorNombre(string nombre);
    
    /**
     * @brief Busca una propiedad por posicion
     * @param posicion Posicion en el tablero
     * @return Propiedad en esa posicion o nullptr
     * Precondicion: 0 <= posicion < 40
     * Postcondicion: Busqueda O(1)
     */
    Propiedad* buscarPorPosicion(int posicion);
    
    /**
     * @brief Obtiene todas las propiedades de un jugador
     * @param jugador Jugador dueno
     * @return Vector con sus propiedades
     * Precondicion: jugador != nullptr
     * Postcondicion: Retorna vector (puede estar vacio)
     */
    vector<Propiedad*> obtenerPropiedadesDe(Jugador* jugador);
    
    /**
     * @brief Obtiene propiedades de un color especifico
     * @param color Color del grupo
     * @return Vector con propiedades de ese color
     * Precondicion: Registro inicializado
     * Postcondicion: Retorna propiedades del color
     */
    vector<Propiedad*> obtenerPropiedadesPorColor(ColorPropiedad color);
    
    /**
     * @brief Obtiene todas las propiedades disponibles
     * @return Vector con propiedades sin dueno
     * Precondicion: Registro inicializado
     * Postcondicion: Retorna propiedades disponibles
     */
    vector<Propiedad*> obtenerDisponibles();
    
    /**
     * @brief Cuenta propiedades en el registro
     * @return Numero total de propiedades
     */
    int contarPropiedades() const;
    
    /**
     * @brief Verifica si una propiedad existe
     * @param nombre Nombre a buscar
     * @return true si existe
     */
    bool existe(string nombre) const;
    
    /**
     * @brief Muestra todas las propiedades registradas
     * Precondicion: Registro inicializado
     * Postcondicion: Imprime informacion de propiedades
     */
    void mostrarTodas() const;
    
    /**
     * @brief Libera todas las propiedades (quita duenos)
     * Precondicion: Registro inicializado
     * Postcondicion: Todas las propiedades sin dueno
     */
    void liberarTodas();
};

#endif