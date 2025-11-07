#ifndef CARTA_H
#define CARTA_H

#include <string>
using namespace std;

// Forward declaration
class Jugador;

/**
 * @brief Tipos de acciones que puede realizar una carta
 */
enum TipoAccionCarta {
    RECIBIR_DINERO,      // El jugador recibe dinero
    PAGAR_DINERO,        // El jugador paga dinero
    MOVER_A_POSICION,    // Mover a una posicion especifica
    AVANZAR_CASILLAS,    // Avanzar N casillas
    RETROCEDER_CASILLAS, // Retroceder N casillas
    IR_CARCEL,           // Ir directamente a la carcel
    SALIR_CARCEL_GRATIS, // Carta para salir de carcel
    PAGAR_POR_PROPIEDADES // Pagar por cada casa/hotel
};

/**
 * @brief Clase que representa una carta del juego
 * 
 * Las cartas pueden ser de Arca Comunal o Casualidad.
 * Cada carta tiene una descripcion y una accion a ejecutar.
 * 
 * Precondicion: descripcion no vacia
 * Postcondicion: Carta con accion definida
 */
class Carta {
private:
    string descripcion;
    TipoAccionCarta tipoAccion;
    int valor;  // Cantidad de dinero, casillas o posicion
    
public:
    /**
     * @brief Constructor
     * @param desc Descripcion de la carta
     * @param tipo Tipo de accion
     * @param val Valor asociado (dinero, posicion, etc)
     * Precondicion: desc no vacio
     * Postcondicion: Carta creada con accion definida
     */
    Carta(string desc, TipoAccionCarta tipo, int val = 0);
    
    /**
     * @brief Destructor
     */
    ~Carta();
    
    /**
     * @brief Ejecuta la accion de la carta sobre un jugador
     * @param jugador Jugador que saco la carta
     * Precondicion: jugador != nullptr
     * Postcondicion: Accion ejecutada sobre el jugador
     */
    void ejecutar(Jugador* jugador);
    
    /**
     * @brief Obtiene la descripcion de la carta
     * @return String con la descripcion
     */
    string getDescripcion() const;
    
    /**
     * @brief Obtiene el tipo de accion
     * @return Tipo de accion de la carta
     */
    TipoAccionCarta getTipoAccion() const;
    
    /**
     * @brief Obtiene el valor asociado
     * @return Valor (dinero, posicion, casillas)
     */
    int getValor() const;
    
    /**
     * @brief Muestra la informacion de la carta
     */
    void mostrar() const;
};

#endif