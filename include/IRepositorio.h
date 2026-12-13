#ifndef IREPOSITORIO_H
#define IREPOSITORIO_H
#include "IColecao.h"
#include "IUsuario.h"
#include "IAtividade.h"
#include "IParticipacao.h"
#include "IJustificativa.h"
#include "IAlerta.h"

class IBanco;

/**
 * @brief Interface do repositório que guarda os dados do sistema.
 *
 * A instância única (singleton) é obtida por Repositorio::instance(), que é static e por isso
 * não pode fazer parte da interface.
 */
class IRepositorio {
public:
    /** @brief Permite destruir um repositório derivado pelo tipo base. */
    virtual ~IRepositorio() {}

    /** @brief Carrega o banco antes de iniciar as sessões. O banco deve viver enquanto estiver em uso. */
    virtual void setBanco(IBanco& banco) = 0;

    /** @brief Remove todos os dados e reinicia o próximo identificador em 100. */
    virtual void clear() = 0;

    /** @brief Fornece o próximo identificador e avança a sequência. @return Novo id (começa em 100). */
    virtual int newId() = 0;

    /** @brief Busca um usuário pelo id. @param id Id procurado. @return Ponteiro ou nullptr se não existir. */
    virtual const IUsuario* findUser(int id) const = 0;
    /** @brief Busca uma atividade pelo id. @param id Id procurado. @return Ponteiro ou nullptr se não existir. */
    virtual const IAtividade* findActivity(int id) const = 0;
    /** @brief Busca uma justificativa pelo id. @param id Id procurado. @return Ponteiro ou nullptr se não existir. */
    virtual const IJustificativa* findJustification(int id) const = 0;

    /** @brief Guarda uma cópia do usuário. @param usuario Usuário a guardar. @throw std::bad_alloc Se faltar memória. */
    virtual void addUser(const IUsuario& usuario) = 0;
    /** @brief Informa quantos usuários há. @return Quantidade. */
    virtual int userCount() const = 0;
    /** @brief Obtém um usuário por posição. @param indice Posição (0..userCount()-1). @return Usuário. @throw std::out_of_range Se a posição for inválida. */
    virtual const IUsuario& userAt(int indice) const = 0;

    /** @brief Guarda uma cópia da atividade. @param atividade Atividade a guardar. @throw std::bad_alloc Se faltar memória. */
    virtual void addActivity(const IAtividade& atividade) = 0;
    /** @brief Informa quantas atividades há. @return Quantidade. */
    virtual int activityCount() const = 0;
    /** @brief Obtém uma atividade por posição. @param indice Posição. @return Atividade. @throw std::out_of_range Se a posição for inválida. */
    virtual const IAtividade& activityAt(int indice) const = 0;

    /** @brief Grava o lote inteiro de participações ou mantém o repositório intacto. @param lista Participações a copiar. @throw std::bad_alloc Se faltar memória. */
    virtual void addParticipation(const IColecao<IParticipacao>& lista) = 0;
    /** @brief Informa quantas participações há. @return Quantidade. */
    virtual int participationCount() const = 0;
    /** @brief Obtém uma participação por posição. @param indice Posição. @return Participação. @throw std::out_of_range Se a posição for inválida. */
    virtual const IParticipacao& participationAt(int indice) const = 0;

    /** @brief Guarda uma cópia da justificativa. @param justificativa Justificativa a guardar. @throw std::bad_alloc Se faltar memória. */
    virtual void addJustification(const IJustificativa& justificativa) = 0;
    /** @brief Informa quantas justificativas há. @return Quantidade. */
    virtual int justificationCount() const = 0;
    /** @brief Obtém uma justificativa por posição (permite tratar o estado). @param indice Posição. @return Justificativa. @throw std::out_of_range Se a posição for inválida. */
    virtual IJustificativa& justificationAt(int indice) = 0;

    /** @brief Guarda uma cópia do alerta. @param alerta Alerta a guardar. @throw std::bad_alloc Se faltar memória. */
    virtual void addAlert(const IAlerta& alerta) = 0;
    /** @brief Informa quantos alertas há. @return Quantidade. */
    virtual int alertCount() const = 0;
    /** @brief Obtém um alerta por posição. @param indice Posição. @return Alerta. @throw std::out_of_range Se a posição for inválida. */
    virtual const IAlerta& alertAt(int indice) const = 0;
private:
    IRepositorio& operator=(const IRepositorio&);
};

#endif
