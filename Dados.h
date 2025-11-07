#ifndef DADOS_H
#define DADOS_H

/**
 * @brief Clase para simular el lanzamiento de dados
 */
class Dados {
private:
    int dado1;
    int dado2;
    bool esDoble;
    
public:
    /**
     * @brief Constructor
     */
    Dados();
    
    /**
     * @brief Lanza los dos dados
     * @return Suma de ambos dados
     */
    int lanzar();
    
    /**
     * @brief Obtiene el valor del primer dado
     */
    int getDado1() const;
    
    /**
     * @brief Obtiene el valor del segundo dado
     */
    int getDado2() const;
    
    /**
     * @brief Obtiene la suma total
     */
    int getTotal() const;
    
    /**
     * @brief Verifica si se sacaron dobles
     */
    bool sonDobles() const;
};

#endif