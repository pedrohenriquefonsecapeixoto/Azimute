#ifndef IFILTROATIVIDADE_H
#define IFILTROATIVIDADE_H
#include <string>
#include "IData.h"

/**
 * @brief Interface dos critérios de busca de atividades (período, situação e seção).
 * idSecao igual a 0 significa "sem seção específica".
 */
class IFiltroAtividade {
public:
    /** @brief Permite destruir um filtro pelo tipo base. */
    virtual ~IFiltroAtividade() {}

    /** @brief Obtém a data inicial do período. @return Data inicial. */
    virtual const IData& start() const = 0;
    /** @brief Obtém a data final do período. @return Data final. */
    virtual const IData& end() const = 0;
    /** @brief Obtém a situação buscada. @return Situação (vazia = qualquer). */
    virtual std::string status() const = 0;
    /** @brief Obtém a seção buscada. @return Id da seção (0 = sem seção específica). */
    virtual int sectionId() const = 0;

};

#endif
