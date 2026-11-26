#ifndef ICONSULTA_H
#define ICONSULTA_H

#include "IColecao.h"

// Contrato de consulta: T = tipo (interface) do resultado, F = tipo (interface) do filtro.
/**
 * @brief Define a interface para consultas que usam um filtro e uma sessão.
 * @tparam T Tipo dos elementos devolvidos pela consulta.
 * @tparam F Tipo do filtro usado na consulta.
 */
template <class T, class F>
class IConsulta {
public:
    /** @brief Inicializa a parte comum de uma consulta. */
    IConsulta() {}

    /** @brief Permite destruir uma implementação derivada pelo tipo base. */
    virtual ~IConsulta() {}

    /**
     * @brief Consulta os elementos de acordo com o filtro e a sessão informados.
     * @param filtro Critérios usados para selecionar os resultados.
     * @param resultado Coleção (criada e destruída por quem chama) que recebe, ao final, os elementos encontrados;
     *        fica como estava se a consulta for negada ou não achar nada.
     * @param idSessao Identificador da sessão de quem solicita a consulta.
     * @return true se a consulta foi permitida e executada (mesmo sem resultados); false se foi negada.
     */
    virtual bool query(const F& filtro, IColecao<T>& resultado, int idSessao) = 0;
private:
    IConsulta(const IConsulta&);
    IConsulta& operator=(const IConsulta&);
};

#endif
