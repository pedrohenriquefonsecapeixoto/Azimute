#ifndef ICOLECAO_H
#define ICOLECAO_H

/**
 * @brief Interface de uma coleção genérica que mantém a ordem de inserção e é acessada por posição.
 *
 * Interface pura: quem usa só enxerga estes métodos. A coleção guarda uma cópia de cada elemento.
 * @tparam T Tipo pelo qual o cliente acessa os elementos (por exemplo, IUsuario).
 */
template <class T>
class IColecao {
public:

    /** @brief Permite destruir uma coleção derivada pelo tipo base. */
    virtual ~IColecao() {}

    /**
     * @brief Adiciona uma cópia do elemento ao final da coleção.
     * @param item Elemento que será copiado para a coleção.
     * @throw std::bad_alloc Se faltar memória para guardar o elemento.
     */
    virtual void add(const T& item) = 0;

    /**
     * @brief Substitui o elemento de uma posição existente por uma cópia de @p item.
     * @param indice Posição (começando em 0) do elemento que será substituído.
     * @param item Novo elemento que ocupará a posição.
     * @throw std::out_of_range Se @p indice não for uma posição válida.
     */
    virtual void set(int indice, const T& item) = 0;

    /**
     * @brief Informa quantos elementos a coleção possui.
     * @return Quantidade de elementos (0 se estiver vazia).
     */
    virtual int size() const = 0;

    /**
     * @brief Obtém o elemento de uma posição.
     * @param indice Posição (começando em 0) do elemento desejado.
     * @return Referência constante para o elemento.
     * @throw std::out_of_range Se @p indice não for uma posição válida.
     */
    virtual const T& at(int indice) const = 0;
};

#endif
