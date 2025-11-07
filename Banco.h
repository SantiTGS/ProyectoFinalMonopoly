#ifndef BANCO_H
#define BANCO_H

#include "Propiedad.h"
#include "Jugador.h"
#include "RegistroPropiedadesHash.h"
#include <vector>
#include <string>
using namespace std;

/**
 * @brief TAD Banco - Estructura propia del Banco
 * 
 * Gestiona el dinero del banco, propiedades disponibles,
 * casas y hoteles, y todas las transacciones del juego.
 * 
 * Precondicion: Banco inicializado con recursos
 * Postcondicion: Mantiene estado financiero del juego
 */
class Banco {
private:
    int dineroTotal;              // Dinero disponible en el banco
    int casasDisponibles;         // Casas que se pueden comprar (32 en Monopoly)
    int hotelesDisponibles;       // Hoteles disponibles (12 en Monopoly)
    RegistroPropiedades* registro; // Registro de todas las propiedades
    int bonoPasarSalida;          // Dinero al pasar por la salida
    
public:
    /**
     * @brief Constructor
     * @param dineroInicial Dinero inicial del banco
     * Precondicion: dineroInicial > 0
     * Postcondicion: Banco creado con recursos iniciales
     */
    Banco(int dineroInicial = 20580);
    
    /**
     * @brief Destructor
     */
    ~Banco();
    
    // ========== TRANSACCIONES DE DINERO ==========
    /**
     * @brief Paga dinero a un jugador
     * @param jugador Jugador que recibe
     * @param monto Cantidad a pagar
     * Precondicion: jugador != nullptr, monto > 0
     * Postcondicion: jugador recibe dinero, banco lo pierde
     */
    void pagarAJugador(Jugador* jugador, int monto);
    
    /**
     * @brief Recibe dinero de un jugador
     * @param jugador Jugador que paga
     * @param monto Cantidad a recibir
     * Precondicion: jugador != nullptr, monto > 0
     * Postcondicion: banco recibe dinero, jugador lo pierde
     */
    void recibirDeJugador(Jugador* jugador, int monto);
    
    /**
     * @brief Paga bono al pasar por la salida
     * @param jugador Jugador que paso por la salida
     * Precondicion: jugador != nullptr
     * Postcondicion: Jugador recibe bono de salida
     */
    void pagarBonoPasarSalida(Jugador* jugador);
    
    /**
     * @brief Paga bono al caer en la salida
     * @param jugador Jugador que cayo en la salida
     * Precondicion: jugador != nullptr
     * Postcondicion: Jugador recibe bono doble
     */
    void pagarBonoCaerSalida(Jugador* jugador);
    
    // ========== GESTION DE PROPIEDADES ==========
    /**
     * @brief Vende una propiedad a un jugador
     * @param propiedad Propiedad a vender
     * @param jugador Comprador
     * @return true si la venta fue exitosa
     * Precondicion: propiedad disponible, jugador con dinero
     * Postcondicion: Jugador es dueno, banco recibe dinero
     */
    bool venderPropiedad(Propiedad* propiedad, Jugador* jugador);
    
    /**
     * @brief Compra una propiedad de un jugador (hipoteca)
     * @param propiedad Propiedad a comprar
     * @param jugador Vendedor
     * @return true si la compra fue exitosa
     * Precondicion: jugador es dueno
     * Postcondicion: Propiedad liberada, jugador recibe dinero
     */
    bool comprarPropiedad(Propiedad* propiedad, Jugador* jugador);
    
    /**
     * @brief Registra una propiedad en el banco
     * @param propiedad Propiedad a registrar
     * Precondicion: propiedad != nullptr
     * Postcondicion: Propiedad en el registro
     */
    void registrarPropiedad(Propiedad* propiedad);
    
    /**
     * @brief Obtiene el registro de propiedades
     * @return Puntero al registro
     */
    RegistroPropiedades* getRegistro();
    
    // ========== GESTION DE CASAS Y HOTELES ==========
    /**
     * @brief Vende una casa a un jugador
     * @param jugador Comprador
     * @param propiedad Propiedad donde construir
     * @return true si se vendio la casa
     * Precondicion: hay casas disponibles, jugador con dinero
     * Postcondicion: Casa construida, casasDisponibles--
     */
    bool venderCasa(Jugador* jugador, Propiedad* propiedad);
    
    /**
     * @brief Vende un hotel a un jugador
     * @param jugador Comprador
     * @param propiedad Propiedad donde construir
     * @return true si se vendio el hotel
     * Precondicion: hay hoteles disponibles, 4 casas en propiedad
     * Postcondicion: Hotel construido, hotelesDisponibles--, casasDisponibles+4
     */
    bool venderHotel(Jugador* jugador, Propiedad* propiedad);
    
    /**
     * @brief Compra casas de vuelta (demoler)
     * @param jugador Vendedor
     * @param propiedad Propiedad con casas
     * @param cantidad Numero de casas a vender
     * Precondicion: propiedad tiene casas
     * Postcondicion: Casas demolidas, jugador recibe 50% del valor
     */
    void comprarCasas(Jugador* jugador, Propiedad* propiedad, int cantidad);
    
    /**
     * @brief Compra hotel de vuelta (demoler)
     * @param jugador Vendedor
     * @param propiedad Propiedad con hotel
     * Precondicion: propiedad tiene hotel
     * Postcondicion: Hotel demolido, jugador recibe 50% del valor
     */
    void comprarHotel(Jugador* jugador, Propiedad* propiedad);
    
    // ========== QUIEBRA ==========
    /**
     * @brief Maneja la quiebra de un jugador
     * @param jugador Jugador que quebro
     * @param acreedor Jugador al que se le debe (nullptr si es al banco)
     * Precondicion: jugador en quiebra
     * Postcondicion: Propiedades transferidas/liberadas
     */
    void gestionarQuiebra(Jugador* jugador, Jugador* acreedor = nullptr);
    
    // ========== INFORMACION ==========
    /**
     * @brief Obtiene el dinero del banco
     * @return Dinero disponible
     */
    int getDinero() const;
    
    /**
     * @brief Obtiene casas disponibles
     * @return Numero de casas
     */
    int getCasasDisponibles() const;
    
    /**
     * @brief Obtiene hoteles disponibles
     * @return Numero de hoteles
     */
    int getHotelesDisponibles() const;
    
    /**
     * @brief Muestra el estado completo del banco
     */
    void mostrarEstado() const;
    
    /**
     * @brief Muestra todas las propiedades disponibles
     */
    void mostrarPropiedadesDisponibles() const;
    
    /**
     * @brief Calcula el valor total de activos de un jugador
     * @param jugador Jugador a evaluar
     * @return Valor total (dinero + propiedades + construcciones)
     */
    int calcularPatrimonio(Jugador* jugador) const;
};

#endif