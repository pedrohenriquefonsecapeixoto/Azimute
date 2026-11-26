#ifndef ISERVICO_H
#define ISERVICO_H
#include "ISessao.h"

/**
 * @brief Interface comum a todos os serviços: controla as sessões autorizadas a usá-los.
 */
class IServico {
public:
    /** @brief Inicializa a parte comum de um serviço. */
    IServico() {}
    /** @brief Permite destruir um serviço derivado pelo tipo base. */
    virtual ~IServico() {}

    /**
     * @brief Registra uma sessão no serviço.
     * @param sessao Sessão a ser registrada (deve continuar existindo enquanto for usada).
     * @return Identificador da sessão no serviço; se já estava registrada, devolve o id existente.
     */
    virtual int add(const ISessao& sessao) = 0;

    /**
     * @brief Remove uma sessão do serviço.
     * @param idSessao Identificador devolvido por add().
     * @return true se a sessão existia e foi removida; false se o id é inválido ou já foi removido.
     */
    virtual bool remove(int idSessao) = 0;
private:
    IServico(const IServico&);
    IServico& operator=(const IServico&);
};

#endif
