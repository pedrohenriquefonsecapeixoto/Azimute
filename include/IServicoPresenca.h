#ifndef ISERVICOPRESENCA_H
#define ISERVICOPRESENCA_H
#include "IServico.h"
#include "IConsulta.h"
#include "IColecao.h"
#include "IUsuario.h"
#include "IParticipacao.h"
#include "IAlerta.h"
#include "IFiltroHistorico.h"
#include "IFiltroAlerta.h"
#include "ICalculoFrequencia.h"

/**
 * @brief Interface do serviço de controle de presença dos jovens nas atividades.
 *
 * Também é Consulta de IParticipacao (filtrada por IFiltroHistorico) e de IAlerta (filtrada por IFiltroAlerta).
 */

class IServicoPresenca : public virtual IServico,
                         public IConsulta<IParticipacao, IFiltroHistorico>,
                         public IConsulta<IAlerta, IFiltroAlerta> {
public:
    virtual ~IServicoPresenca() = default;

    using IConsulta<IParticipacao, IFiltroHistorico>::query;
    using IConsulta<IAlerta, IFiltroAlerta>::query;

    /** @brief Troca o cálculo deste serviço. A estratégia deve viver enquanto estiver em uso. */
    virtual void setCalculo(ICalculoFrequencia& calculo) = 0;

    /**
     * @brief Lista os jovens de uma atividade (a turma que será chamada).
     * @param idAtividade Identificador da atividade.
     * @param membros Coleção (criada por quem chama) que recebe os jovens da atividade.
     * @param idSessao Sessão de quem requisita (Chefe Escotista da mesma seção da atividade).
     * @return true se a atividade existe e o usuário tem permissão; false caso contrário.
     * @throw std::bad_alloc Se faltar memória.
     */
    virtual bool listMembers(int idAtividade, IColecao<IUsuario>& membros, int idSessao) const = 0;

    /**
     * @brief Registra a presença de um único jovem em uma atividade.
     * @param idAtividade Identificador da atividade.
     * @param participacao Participação (jovem e situação) a registrar.
     * @param idSessao Sessão de quem requisita.
     * @return true se registrou; false se foi recusado (regras em record() de lista).
     * @throw std::bad_alloc Se faltar memória.
     */
    virtual bool record(int idAtividade, const IParticipacao& participacao, int idSessao) = 0;

    /**
     * @brief Registra a presença de vários jovens de uma vez, de forma "tudo ou nada".
     * Recusa se: a atividade não existe, está cancelada ou não terminou; o usuário não é o Chefe da seção;
     * a lista é vazia; a situação não é Presente, Ausente ou Atraso; o jovem não pertence à atividade ou já
     * tem presença registrada (ou aparece repetido).
     * @param idAtividade Identificador da atividade.
     * @param lista Participações (uma por jovem) a registrar.
     * @param idSessao Sessão de quem requisita.
     * @return true se todas foram gravadas; false se nada foi gravado.
     * @throw std::bad_alloc Se faltar memória.
     */
    virtual bool record(int idAtividade, const IColecao<IParticipacao>& lista, int idSessao) = 0;

    /**
     * @brief Calcula os minutos entre o fim da atividade e o primeiro registro de presença.
     * @param idAtividade Identificador da atividade.
     * @param minutos Parâmetro de saída (0 se o registro foi feito antes do fim previsto).
     * @param idSessao Sessão de quem requisita.
     * @return true se calculou; false se a atividade não existe, não há permissão ou não há presença registrada.
     */
    virtual bool recordingTime(int idAtividade, int& minutos, int idSessao) const = 0;

    /**
     * @brief Calcula o percentual de presença: (Presente + Atraso) / total * 100.
     * Usa as mesmas regras de acesso da consulta de histórico.
     * @param filtro Filtro do histórico.
     * @param percentual Parâmetro de saída, de 0 a 100.
     * @param idSessao Sessão de quem requisita.
     * @return true se calculou; false se o acesso foi negado ou não há registros.
     * @throw std::bad_alloc Se faltar memória.
     */
    virtual bool attendancePercentage(const IFiltroHistorico& filtro, double& percentual, int idSessao) = 0;

    /**
     * @brief Gera os alertas das justificativas pendentes (rotina interna do sistema); não duplica alertas.
     * @param idSessao Sessão do usuário de papel "Sistema".
     * @return true se a rotina foi executada; false se a sessão é inválida ou não é do sistema.
     * @throw std::bad_alloc Se faltar memória.
     */
    virtual bool generatePendingAlerts(int idSessao) = 0;
};

#endif
