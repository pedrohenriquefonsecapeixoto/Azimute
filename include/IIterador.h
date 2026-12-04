#ifndef IITERADOR_H
#define IITERADOR_H

/**
 * @brief Interface de um iterador que percorre uma coleção, elemento por elemento.
 *
 * Uso típico: enquanto hasNext() for verdadeiro, chame next() para obter o próximo elemento.
 * @tparam T Tipo dos elementos percorridos.
 */
template <class T>
class IIterador {
public:

    /** @brief Permite destruir um iterador derivado pelo tipo base. */
    virtual ~IIterador() {}

    /**
     * @brief Verifica se ainda existem elementos a percorrer.
     * @return true se há um próximo elemento; false caso contrário.
     */
    virtual bool hasNext() const = 0;

    /**
     * @brief Devolve o elemento atual e avança para o próximo.
     * @return Referência constante para o elemento atual.
     * @throw std::out_of_range Se não houver mais elementos (chame hasNext() antes).
     */
    virtual const T& next() = 0;
};

#endif
