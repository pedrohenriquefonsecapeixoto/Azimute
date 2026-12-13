#ifndef IJUSTIFICATIVA_H
#define IJUSTIFICATIVA_H
#include <string>

/**
 * @brief Interface da justificativa de um integrante para uma atividade e seu estado de análise.
 */
class IJustificativa {
public:
    /** @brief Permite destruir uma justificativa derivada pelo tipo base. */
    virtual ~IJustificativa() {}

    /** @brief Consulta o identificador da justificativa. @return Id. */
    virtual int id() const = 0;
    /** @brief Consulta o integrante que justificou. @return Id do integrante. */
    virtual int memberId() const = 0;
    /** @brief Consulta a atividade justificada. @return Id da atividade. */
    virtual int activityId() const = 0;
    /** @brief Consulta a seção associada. @return Id da seção. */
    virtual int sectionId() const = 0;
    /** @brief Consulta o estado de análise. @return Pendente, Aceita ou Recusada. */
    virtual std::string status() const = 0;
    /** @brief Consulta o motivo informado pelo integrante. */
    virtual std::string reason() const = 0;
    /**
     * @brief Substitui o estado de análise.
     * @param estado Novo estado (Pendente, Aceita ou Recusada).
     */
    virtual void setStatus(const std::string& estado) = 0;
};

#endif
