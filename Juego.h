#ifndef JUEGO_H
#define JUEGO_H

#include "Jugador.h"
#include "Tablero.h"
#include "Banco.h"
#include "Dados.h"
#include "MazoCartas.h"
#include <vector>
#include <string>
using namespace std;

/**
 * @brief Controlador principal del juego Monopoly
 */
class Juego {
private:
    vector<Jugador*> jugadores;
    Tablero* tablero;
    Banco* banco;
    Dados* dados;
    MazoCartas* arcaComunal;
    MazoCartas* casualidad;
    
    int turnoActual;
    bool juegoTerminado;
    
public:
    /**
     * @brief Constructor
     */
    Juego();
    
    /**
     * @brief Destructor
     */
    ~Juego();
    
    /**
     * @brief Inicializa el juego
     */
    void inicializar();
    
    /**
     * @brief Agrega un jugador al juego
     */
    void agregarJugador(string nombre);
    
    /**
     * @brief Inicia el juego
     */
    void iniciar();
    
    /**
     * @brief Procesa un turno completo
     */
    void procesarTurno();
    
    /**
     * @brief Lanza los dados y mueve al jugador
     */
    void tirarDados();
    
    /**
     * @brief Compra la propiedad actual
     */
    void comprarPropiedad();
    
    /**
     * @brief Construye casa en una propiedad
     */
    void construirCasa(string nombrePropiedad);
    
    /**
     * @brief Construye hotel en una propiedad
     */
    void construirHotel(string nombrePropiedad);
    
    /**
     * @brief Hipoteca una propiedad
     */
    void hipotecar(string nombrePropiedad);
    
    /**
     * @brief Muestra el estado del juego
     */
    void mostrarEstado();
    
    /**
     * @brief Muestra propiedades del jugador actual
     */
    void mostrarPropiedades();
    
    /**
     * @brief Termina el turno actual
     */
    void terminarTurno();
    
    /**
     * @brief Verifica si el juego termino
     */
    bool haTerminado();
    
    /**
     * @brief Obtiene el jugador actual
     */
    Jugador* getJugadorActual();
    
    /**
     * @brief Muestra el ganador
     */
    void mostrarGanador();
};

#endif