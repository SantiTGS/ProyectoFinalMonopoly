#ifndef MAZOCARTAS_H
#define MAZOCARTAS_H

#include "Carta.h"
#include <stack>
#include <queue>
#include <string>
using namespace std;

/**
 * @brief TAD MazoCartas - Implementado como Stack (Pila)
 * 
 * Gestiona las cartas de Arca Comunal o Casualidad.
 * Usa una pila (LIFO) para sacar cartas desde arriba.
 * Las cartas usadas van a una cola para ser rebarajadas.
 * 
 * Precondicion: Mazo inicializado con cartas
 * Postcondicion: Mantiene orden LIFO, permite rebarajar
 */
class MazoCartas {
private:
    stack<Carta*> cartas;           // Pila de cartas (LIFO)
    queue<Carta*> cartasUsadas;     // Cola de cartas ya sacadas
    string tipo;                     // "Arca Comunal" o "Casualidad"
    int numCartasOriginales;        // Para saber cuando rebarajar
    
public:
    /**
     * @brief Constructor
     * @param tipoDeMazo Nombre del tipo de mazo
     * Precondicion: tipoDeMazo no vacio
     * Postcondicion: Mazo vacio creado
     */
    MazoCartas(string tipoDeMazo);
    
    /**
     * @brief Destructor
     * Precondicion: Mazo existe
     * Postcondicion: Memoria liberada
     */
    ~MazoCartas();
    
    /**
     * @brief Agrega una carta al mazo (push)
     * @param carta Carta a agregar
     * Precondicion: carta != nullptr
     * Postcondicion: Carta agregada al tope de la pila
     */
    void agregarCarta(Carta* carta);
    
    /**
     * @brief Saca la carta del tope (pop)
     * @return Carta sacada
     * Precondicion: Mazo no vacio
     * Postcondicion: Carta removida del tope, agregada a usadas
     */
    Carta* sacarCarta();
    
    /**
     * @brief Devuelve una carta al mazo de usadas
     * @param carta Carta a devolver
     * Precondicion: carta != nullptr
     * Postcondicion: Carta en cola de usadas
     */
    void devolverCarta(Carta* carta);
    
    /**
     * @brief Baraja el mazo (reordena aleatoriamente)
     * Precondicion: Mazo tiene cartas
     * Postcondicion: Cartas reordenadas aleatoriamente
     */
    void barajar();
    
    /**
     * @brief Verifica si el mazo esta vacio
     * @return true si no hay cartas
     */
    bool estaVacio() const;
    
    /**
     * @brief Obtiene el numero de cartas en el mazo
     * @return Cantidad de cartas disponibles
     */
    int getCantidadCartas() const;
    
    /**
     * @brief Obtiene el tipo de mazo
     * @return Nombre del tipo
     */
    string getTipo() const;
    
    /**
     * @brief Muestra informacion del mazo
     */
    void mostrarInfo() const;
    
    /**
     * @brief Recicla cartas usadas al mazo y rebaraja
     * Precondicion: Mazo vacio o casi vacio
     * Postcondicion: Cartas usadas reintegradas y barajadas
     */
    void reciclarCartas();
    
    /**
     * @brief Crea el mazo de Arca Comunal con cartas predefinidas
     * Precondicion: Mazo vacio
     * Postcondicion: 16 cartas de Arca Comunal creadas
     */
    void crearMazoArcaComunal();
    
    /**
     * @brief Crea el mazo de Casualidad con cartas predefinidas
     * Precondicion: Mazo vacio
     * Postcondicion: 16 cartas de Casualidad creadas
     */
    void crearMazoCasualidad();
};

#endif