#ifndef TIPOSCASILLA_H
#define TIPOSCASILLA_H

#include "Casilla.h"

/**
 * @brief Casilla de Salida (GO)
 * Los jugadores reciben dinero al pasar por aquí
 */
class CasillaSalida : public Casilla {
private:
    int bonoPasar; // Dinero al pasar
    int bonoLlegar; // Dinero al caer exactamente
    
public:
    CasillaSalida(int posicion);
    void accionAlCaer(Jugador* jugador) override;
    int getBonoPasar() const;
};

/**
 * @brief Casilla de Parking Gratis
 * Sin acción especial (descanso)
 */
class CasillaParking : public Casilla {
public:
    CasillaParking(int posicion);
    void accionAlCaer(Jugador* jugador) override;
};

/**
 * @brief Casilla de Cárcel (solo visitando)
 */
class CasillaCarcel : public Casilla {
public:
    CasillaCarcel(int posicion);
    void accionAlCaer(Jugador* jugador) override;
};

/**
 * @brief Casilla "Ve a la Cárcel"
 */
class CasillaIrCarcel : public Casilla {
public:
    CasillaIrCarcel(int posicion);
    void accionAlCaer(Jugador* jugador) override;
};

/**
 * @brief Casilla de Impuesto
 */
class CasillaImpuesto : public Casilla {
private:
    int monto;
    
public:
    CasillaImpuesto(string nombre, int posicion, int monto);
    void accionAlCaer(Jugador* jugador) override;
    int getMonto() const;
};

/**
 * @brief Casilla de Arca Comunal
 */
class CasillaArcaComunal : public Casilla {
public:
    CasillaArcaComunal(int posicion);
    void accionAlCaer(Jugador* jugador) override;
};

/**
 * @brief Casilla de Casualidad
 */
class CasillaCasualidad : public Casilla {
public:
    CasillaCasualidad(int posicion);
    void accionAlCaer(Jugador* jugador) override;
};

#endif