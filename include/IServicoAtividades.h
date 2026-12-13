#ifndef ISERVICOATIVIDADES_H
#define ISERVICOATIVIDADES_H
#include "IServico.h"
#include "IConsulta.h"
#include "IRegra.h"
#include "IAtividade.h"
#include "IDadosAtividade.h"
#include "IFiltroAtividade.h"

/**
 * @brief Interface do serviço de atividades: o Chefe Escotista registra e consulta as da sua seção.
 */

class IServicoAtividades : public virtual IServico, public IConsulta<IAtividade, IFiltroAtividade> {
public:
    virtual ~IServicoAtividades() = default;

    using IServico::add; // mantém visível o add(sessão) ao lado do add(regra)

    /**
     * @brief Registra uma nova atividade para a seção do Chefe logado.
     * A atividade nasce "Confirmada" e todos os jovens da seção são inscritos nela.
     * @param dados Dados da atividade (título, data, horário, local, tipo e ramo são obrigatórios).
     * @param atividade Parâmetro de saída: recebe a atividade criada; só é alterado em caso de sucesso.
     * @param idSessao Sessão de quem registra (deve ser Chefe Escotista).
     * @return true se registrou; false se a sessão é inválida, o usuário não é Chefe, os dados são
     *         inválidos ou uma regra não permitiu.
     * @throw std::bad_alloc Se faltar memória.
     */
    virtual bool registrar(const IDadosAtividade& dados, IAtividade& atividade, int idSessao) = 0;

    /**
     * @brief Adiciona uma regra de validação do cliente para o registro de atividades.
     * @param regra Regra aplicada em registrar() (deve continuar existindo enquanto for usada).
     * @throw std::bad_alloc Se faltar memória.
     */
    virtual void add(const IRegra<IDadosAtividade>& regra) = 0;

    /** @brief Substitui uma regra registrada, preservando as outras validações.
     * A nova regra deve continuar existindo enquanto estiver registrada.
     * @return false se a regra anterior não estava registrada.
     */
    virtual bool substituirRegra(const IRegra<IDadosAtividade>& anterior,
                                 const IRegra<IDadosAtividade>& nova) = 0;
};

#endif
