#ifndef IPARTICIPACAO_H
#define IPARTICIPACAO_H
#include <string>
#include <ctime>

/**
 * @brief Interface da presença, ausência ou atraso de um integrante em uma atividade.
 */
class IParticipacao {
public:
    /** @brief Permite destruir uma participação derivada pelo tipo base. */
    virtual ~IParticipacao() {}

    /** @brief Consulta o integrante. @return Id do integrante. */
    virtual int memberId() const = 0;
    /** @brief Consulta a situação. @return Presente, Ausente ou Atraso. */
    virtual std::string status() const = 0;
    /** @brief Consulta a atividade associada. @return Id da atividade; zero enquanto não houver associação. */
    virtual int activityId() const = 0;
    /** @brief Consulta o instante do registro. @return Instante (zero enquanto não associado). */
    virtual std::time_t recordedAt() const = 0;
    /**
     * @brief Associa a participação a uma atividade e a um instante de registro.
     * @param idAtividade Identificador da atividade.
     * @param quando Instante do registro.
     */
    virtual void attach(int idAtividade, std::time_t quando) = 0;

};

#endif
