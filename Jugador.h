#ifndef JUGADOR_H
#define JUGADOR_H

#include <string>
#include <vector>
using namespace std;

// Forward declarations
class Propiedad;

/**
 * @brief Representa un jugador del Monopoly
 * 
 * Mantiene estado del jugador: dinero, posición, propiedades,
 * estado de cárcel, etc.
 */
class Jugador {
private:
    string nombre;
    int dinero;
    int posicion;
    vector<Propiedad*> propiedades;
    bool enCarcel;
    int turnosEnCarcel;
    int turnosSinCarcel; // Turnos con dobles para salir de cárcel
    bool activo; // Si aún está en el juego (no quebrado)
    
public:
    /**
     * @brief Constructor
     * @param nombre Nombre del jugador
     * @param dineroInicial Dinero inicial (generalmente 1500)
     */
    Jugador(string nombre, int dineroInicial = 1500);
    
    /**
     * @brief Destructor
     */
    ~Jugador();
    
    // ========== MOVIMIENTO ==========
    /**
     * @brief Mueve al jugador N casillas adelante
     * @param pasos Número de casillas a avanzar
     */
    void mover(int pasos);
    
    /**
     * @brief Mueve al jugador a una posición específica
     * @param nuevaPosicion Posición destino (0-39)
     */
    void moverA(int nuevaPosicion);
    
    // ========== DINERO ==========
    /**
     * @brief Añade dinero al jugador
     * @param monto Cantidad a recibir
     */
    void recibirDinero(int monto);
    
    /**
     * @brief Resta dinero al jugador
     * @param monto Cantidad a pagar
     * @return true si pudo pagar, false si se quedó sin dinero
     */
    bool pagarDinero(int monto);
    
    /**
     * @brief Paga renta a otro jugador
     * @param monto Cantidad de renta
     * @param dueno Jugador dueño de la propiedad
     */
    void pagarRenta(int monto, Jugador* dueno);
    
    // ========== PROPIEDADES ==========
    /**
     * @brief Añade una propiedad al jugador
     * @param prop Propiedad adquirida
     */
    void agregarPropiedad(Propiedad* prop);
    
    /**
     * @brief Remueve una propiedad del jugador
     * @param prop Propiedad a remover
     */
    void removerPropiedad(Propiedad* prop);
    
    /**
     * @brief Obtiene todas las propiedades del jugador
     * @return Vector con las propiedades
     */
    vector<Propiedad*> getPropiedades() const;
    
    /**
     * @brief Cuenta el número de propiedades
     * @return Número de propiedades
     */
    int contarPropiedades() const;
    
    // ========== CÁRCEL ==========
    /**
     * @brief Envía al jugador a la cárcel
     */
    void irACarcel();
    
    /**
     * @brief Libera al jugador de la cárcel
     */
    void salirDeCarcel();
    
    /**
     * @brief Incrementa turnos en cárcel
     */
    void incrementarTurnosCarcel();
    
    /**
     * @brief Verifica si está en cárcel
     * @return true si está en cárcel
     */
    bool estaEnCarcel() const;
    
    /**
     * @brief Obtiene turnos en cárcel
     * @return Número de turnos en cárcel
     */
    int getTurnosEnCarcel() const;
    
    // ========== QUIEBRA ==========
    /**
     * @brief Marca al jugador como quebrado/fuera del juego
     */
    void declararQuiebra();
    
    /**
     * @brief Verifica si el jugador sigue activo
     * @return true si está activo
     */
    bool estaActivo() const;
    
    // ========== GETTERS ==========
    string getNombre() const;
    int getDinero() const;
    int getPosicion() const;
    
    // ========== INFORMACIÓN ==========
    /**
     * @brief Muestra el estado completo del jugador
     */
    void mostrarEstado() const;
};

#endif