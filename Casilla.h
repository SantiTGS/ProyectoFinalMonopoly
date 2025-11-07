#ifndef CASILLA_H
#define CASILLA_H

#include <string>
using namespace std;

// Forward declaration
class Jugador;

enum TipoCasilla {
    SALIDA,
    PROPIEDAD,
    ARCA_COMUNAL,
    CASUALIDAD,
    IMPUESTO,
    ESTACION,
    SERVICIO,
    CARCEL,
    PARKING_GRATIS,
    IR_A_CARCEL
};

/**
 * @brief Clase abstracta base para todas las casillas del tablero
 * 
 * Cada tipo de casilla hereda de esta clase e implementa
 * su comportamiento específico al caer en ella.
 */
class Casilla {
protected:
    string nombre;
    TipoCasilla tipo;
    int posicion;

public:
    /**
     * @brief Constructor de Casilla
     * @param nombre Nombre de la casilla
     * @param tipo Tipo de casilla
     * @param posicion Posición en el tablero (0-39)
     */
    Casilla(string nombre, TipoCasilla tipo, int posicion);
    
    /**
     * @brief Destructor virtual
     */
    virtual ~Casilla();
    
    /**
     * @brief Acción que se ejecuta cuando un jugador cae en la casilla
     * @param jugador Jugador que cayó en la casilla
     */
    virtual void accionAlCaer(Jugador* jugador) = 0;
    
    // Getters
    string getNombre() const;
    TipoCasilla getTipo() const;
    int getPosicion() const;
    
    /**
     * @brief Obtiene descripción de la casilla
     * @return String con la descripción
     */
    virtual string getDescripcion() const;
};

#endif