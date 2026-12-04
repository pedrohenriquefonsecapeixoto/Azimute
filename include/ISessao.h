#ifndef ISESSAO_H
#define ISESSAO_H
#include "IUsuario.h"

/**
 * @brief Interface de quem está logado no sistema (a sessão aponta para o usuário, sem duplicá-lo).
 */
class ISessao {
public:
    /** @brief Permite destruir uma sessão derivada pelo tipo base. */
    virtual ~ISessao() {}

    /** @brief Obtém o usuário logado. @return Referência constante para o usuário da sessão. */
    virtual const IUsuario& user() const = 0;
};

#endif
