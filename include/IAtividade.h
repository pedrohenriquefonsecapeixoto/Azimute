#ifndef IATIVIDADE_H
#define IATIVIDADE_H
#include <string>
#include <vector>
#include "IDadosAtividade.h"

/**
 * @brief Interface de uma atividade ou evento de uma seção e dos integrantes inscritos.
 */
class IAtividade {
public:
    /** @brief Permite destruir uma atividade derivada pelo tipo base. */
    virtual ~IAtividade() {}

    /** @brief Consulta o identificador da atividade. @return Id. */
    virtual int id() const = 0;
    /** @brief Consulta os dados da atividade. @return Referência constante para os dados. */
    virtual const IDadosAtividade& details() const = 0;
    /** @brief Consulta a seção da atividade. @return Id da seção. */
    virtual int sectionId() const = 0;
    /** @brief Consulta a situação. @return Confirmada, Realizada ou Cancelada. */
    virtual std::string status() const = 0;
    /** @brief Consulta os integrantes inscritos. @return Ids dos integrantes (vazio se não há inscrições). */
    virtual const std::vector<int>& members() const = 0;
    /**
     * @brief Inscreve um integrante na atividade.
     * @param idIntegrante Identificador do integrante.
     * @throw std::bad_alloc Se faltar memória para ampliar a lista.
     */
    virtual void enroll(int idIntegrante) = 0;

    /**
     * @brief Copia o id, os dados, a seção, a situação e os integrantes de outra atividade para esta.
     * @param outro Atividade cujos dados serão copiados.
     */
    virtual IAtividade& operator=(const IAtividade& outro) = 0;

};

#endif
