#ifndef TABLERO_H
#define TABLERO_H

#include "Casilla.h"
#include <map>
#include <string>
using namespace std;

/**
 * @brief Nodo de la lista circular doblemente enlazada
 */
struct NodoCasilla {
    Casilla* casilla;
    NodoCasilla* siguiente;
    NodoCasilla* anterior;
    
    NodoCasilla(Casilla* cas) : casilla(cas), siguiente(nullptr), anterior(nullptr) {}
};

/**
 * @brief TAD Tablero - Lista Circular Doblemente Enlazada
 * 
 * Representa el tablero de Monopoly con 40 casillas conectadas
 * de forma circular. Permite moverse hacia adelante y atras.
 * 
 * Precondicion: El tablero debe inicializarse con crearTablero()
 * Postcondicion: Mantiene 40 casillas en orden circular
 */
class Tablero {
private:
    NodoCasilla* inicio;  // Apunta a la casilla 0 (Salida)
    int numCasillas;
    map<int, NodoCasilla*> indice;  // Para acceso rapido O(log n)
    
    /**
     * @brief Inserta una casilla al final del tablero (uso interno)
     * @param casilla Casilla a insertar
     * Precondicion: casilla != nullptr, posicion < 40
     * Postcondicion: Casilla agregada y enlaces actualizados
     */
    void insertarCasilla(Casilla* casilla);
    
    /**
     * @brief Libera toda la memoria del tablero
     * Precondicion: El tablero ha sido creado
     * Postcondicion: Todos los nodos son liberados
     */
    void destruirTablero();
    
public:
    /**
     * @brief Constructor
     * Precondicion: Ninguna
     * Postcondicion: Tablero vacio creado
     */
    Tablero();
    
    /**
     * @brief Destructor
     * Precondicion: Tablero existe
     * Postcondicion: Memoria liberada
     */
    ~Tablero();
    
    /**
     * @brief Obtiene una casilla por su posicion
     * @param posicion Posicion en el tablero (0-39)
     * @return Puntero a la casilla
     * Precondicion: 0 <= posicion < 40
     * Postcondicion: Retorna la casilla en esa posicion
     */
    Casilla* obtenerCasilla(int posicion);
    
    /**
     * @brief Avanza N casillas desde una posicion
     * @param posicionActual Posicion inicial
     * @param pasos Numero de casillas a avanzar
     * @return Casilla destino
     * Precondicion: 0 <= posicionActual < 40, pasos > 0
     * Postcondicion: Retorna casilla despues de avanzar
     */
    Casilla* avanzarDesde(int posicionActual, int pasos);
    
    /**
     * @brief Retrocede N casillas desde una posicion
     * @param posicionActual Posicion inicial
     * @param pasos Numero de casillas a retroceder
     * @return Casilla destino
     * Precondicion: 0 <= posicionActual < 40, pasos > 0
     * Postcondicion: Retorna casilla despues de retroceder
     */
    Casilla* retrocederDesde(int posicionActual, int pasos);
    
    /**
     * @brief Obtiene el numero de casillas en el tablero
     * @return Numero de casillas
     * Precondicion: Tablero existe
     * Postcondicion: Retorna numCasillas
     */
    int getNumCasillas() const;
    
    /**
     * @brief Busca una casilla por nombre
     * @param nombre Nombre de la casilla
     * @return Casilla encontrada o nullptr
     * Precondicion: Tablero creado
     * Postcondicion: Retorna casilla si existe
     */
    Casilla* buscarCasillaPorNombre(string nombre);
    
    /**
     * @brief Muestra todo el tablero
     * Precondicion: Tablero creado con casillas
     * Postcondicion: Imprime informacion de todas las casillas
     */
    void mostrarTablero() const;
    
    /**
     * @brief Crea el tablero completo de Monopoly con 40 casillas
     * Se llama automaticamente en el constructor
     * Precondicion: Tablero vacio
     * Postcondicion: 40 casillas creadas y enlazadas circularmente
     */
    void crearTablero();
};

#endif