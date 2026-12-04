#ifndef IFILTROHISTORICO_H
#define IFILTROHISTORICO_H
#include "IData.h"

/**
 * @brief Interface dos critérios de busca do histórico de presença (período, integrante e seção).
 * idIntegrante igual a 0 significa o próprio usuário (ou a seção inteira, se idSecao != 0).
 */
class IFiltroHistorico {
public:
    /** @brief Permite destruir um filtro pelo tipo base. */
    virtual ~IFiltroHistorico() {}

    /** @brief Obtém a data inicial do período. @return Data inicial. */
    virtual const IData& start() const = 0;
    /** @brief Obtém a data final do período. @return Data final. */
    virtual const IData& end() const = 0;
    /** @brief Obtém o integrante buscado. @return Id do integrante. */
    virtual int memberId() const = 0;
    /** @brief Obtém a seção buscada. @return Id da seção (0 = sem seção). */
    virtual int sectionId() const = 0;

};

#endif
