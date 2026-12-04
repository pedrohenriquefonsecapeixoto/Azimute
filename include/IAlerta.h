#ifndef IALERTA_H
#define IALERTA_H

/**
 * @brief Interface de um alerta que relaciona um destinatário a uma justificativa pendente.
 */
class IAlerta {
public:
    /** @brief Permite destruir um alerta derivado pelo tipo base. */
    virtual ~IAlerta() {}

    /** @brief Consulta o destinatário. @return Id do usuário que recebe o alerta. */
    virtual int recipientId() const = 0;
    /** @brief Consulta a justificativa associada. @return Id da justificativa. */
    virtual int justificationId() const = 0;

};

#endif
