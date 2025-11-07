#ifndef PROPIEDAD_H
#define PROPIEDAD_H

#include "Casilla.h"
#include <string>
using namespace std;

// Forward declaration
class Jugador;

/**
 * @brief Tipos de propiedades
 */
enum TipoPropiedad {
    PROP_CALLE,      // Propiedad normal con color
    PROP_ESTACION,   // Estacion de tren
    PROP_SERVICIO    // Compania de agua o luz
};

/**
 * @brief Colores de las propiedades (grupos)
 */
enum ColorPropiedad {
    MARRON,
    CELESTE,
    ROSA,
    NARANJA,
    ROJO,
    AMARILLO,
    VERDE,
    AZUL,
    SIN_COLOR  // Para estaciones y servicios
};

/**
 * @brief Clase que representa una propiedad comprable
 *
 * Incluye calles, estaciones y servicios publicos.
 * Precondicion: Precio y renta deben ser positivos
 * Postcondicion: Mantiene informacion de dueno y estado
 */
class Propiedad : public Casilla {
protected:
    TipoPropiedad tipoPropiedad;
    ColorPropiedad color;
    int precioCompra;
    int rentaBase;
    Jugador* dueno;
    bool hipotecada;

    // Para calles
    int numCasas;
    int numHoteles;
    int precioCasa;
    int precioHotel;

public:
    /**
     * @brief Constructor para calle normal
     * @param nombre Nombre de la propiedad
     * @param posicion Posicion en el tablero
     * @param precio Precio de compra
     * @param renta Renta base
     * @param color Color/grupo
     * @param precioCasa Precio de cada casa
     * Precondicion: precio > 0, renta > 0
     * Postcondicion: Propiedad creada sin dueno
     */
    Propiedad(string nombre, int posicion, int precio, int renta,
              ColorPropiedad color, int precioCasa = 0);

    /**
     * @brief Constructor para estaciones y servicios
     * @param nombre Nombre
     * @param posicion Posicion
     * @param precio Precio
     * @param tipo Tipo de propiedad
     * Precondicion: precio > 0
     * Postcondicion: Propiedad especial creada
     */
    Propiedad(string nombre, int posicion, int precio, TipoPropiedad tipo);

    /**
     * @brief Destructor
     */
    ~Propiedad();

    /**
     * @brief Accion al caer en la propiedad
     * @param jugador Jugador que cayo
     * Precondicion: jugador != nullptr
     * Postcondicion: Se ofrece compra o se cobra renta
     */
    void accionAlCaer(Jugador* jugador) override;

    // ========== COMPRA Y VENTA ==========
    /**
     * @brief Asigna un dueno a la propiedad
     * @param jugador Nuevo dueno
     * Precondicion: propiedad sin dueno
     * Postcondicion: jugador es el dueno
     */
    void comprar(Jugador* jugador);

    /**
     * @brief Verifica si la propiedad esta disponible
     * @return true si no tiene dueno
     */
    bool estaDisponible() const;

    /**
     * @brief Libera la propiedad (quita dueno)
     * Precondicion: propiedad tiene dueno
     * Postcondicion: propiedad sin dueno
     */
    void liberar();

    // ========== RENTA ==========
    /**
     * @brief Calcula la renta actual
     * @return Monto de renta a pagar
     * Precondicion: propiedad tiene dueno
     * Postcondicion: Retorna renta segun casas/hoteles
     */
    int calcularRenta() const;

    // ========== CONSTRUCCION ==========
    /**
     * @brief Construye una casa
     * @return true si se pudo construir
     * Precondicion: dueno tiene dinero suficiente
     * Postcondicion: numCasas incrementado
     */
    bool construirCasa();

    /**
     * @brief Construye un hotel
     * @return true si se pudo construir
     * Precondicion: tiene 4 casas
     * Postcondicion: 4 casas -> 1 hotel
     */
    bool construirHotel();

    /**
     * @brief Verifica si se puede construir
     * @return true si es posible
     */
    bool puedeConstuir() const;

    // ========== HIPOTECA ==========
    /**
     * @brief Hipoteca la propiedad
     * Precondicion: no hipotecada, sin construcciones
     * Postcondicion: hipotecada = true
     */
    void hipotecar();

    /**
     * @brief Levanta la hipoteca
     * Precondicion: hipotecada = true
     * Postcondicion: hipotecada = false
     */
    void levantarHipoteca();

    /**
     * @brief Verifica si esta hipotecada
     */
    bool estaHipotecada() const;

    // ========== GETTERS ==========
    TipoPropiedad getTipoPropiedad() const;
    ColorPropiedad getColor() const;
    int getPrecioCompra() const;
    int getRentaBase() const;
    Jugador* getDueno() const;
    int getNumCasas() const;
    int getNumHoteles() const;
    int getPrecioCasa() const;

    /**
     * @brief Obtiene el nombre del color
     * @return String con el nombre del color
     */
    string getNombreColor() const;

    /**
     * @brief Descripcion completa de la propiedad
     */
    string getDescripcion() const override;

    /**
     * @brief Muestra informacion detallada
     */
    void mostrarInfo() const;
};

#endif